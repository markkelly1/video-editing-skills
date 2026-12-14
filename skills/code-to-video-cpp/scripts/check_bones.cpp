// Audit one rigid joint chain per stream, in model or world space before projection.
// Each row: time x0 y0 z0 x1 y1 z1 ...  The first row is the reference pose.
// Use the actual post-constraint transforms. Include fractional exposure times.
// Exit 0 within tolerance, 1 drift, 2 invalid input. No renderer dependencies.
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Peak { double magnitude=0, time=0, length=0; };

static int check(std::istream& in, double limit) {
    std::vector<double> ref;
    std::vector<Peak> peak;
    std::string line;
    size_t rows=0, n=0;
    double prev=0;
    while (std::getline(in,line)) {
        ++n;
        line=line.substr(0,line.find('#'));
        std::istringstream s(line);
        std::vector<double> v;
        auto bad=[&] { throw std::runtime_error("Invalid sample on line "+std::to_string(n)); };
        std::string token;
        while (s>>token) {
            char* end=nullptr;
            double x=std::strtod(token.c_str(),&end);
            if(end==token.c_str() || *end || !std::isfinite(x)) bad();
            v.push_back(x);
        }
        if(v.empty()) continue;
        if(v.size()<7 || (v.size()-1)%3 || (rows && (v.size()!=4+3*ref.size() || v[0]<=prev))) bad();
        prev=v[0];
        for(size_t k=4;k<v.size();k+=3) {
            const double dist=std::hypot(v[k]-v[k-3],v[k+1]-v[k-2],v[k+2]-v[k-1]);
            if(!std::isfinite(dist) || (!rows && dist==0)) bad();
            if(!rows) {ref.push_back(dist);peak.push_back({0,prev,dist});continue;}
            const size_t j=(k-4)/3;
            double drift=100*std::abs(dist-ref[j])/ref[j];
            if(!std::isfinite(drift)) bad();
            if(drift>peak[j].magnitude) peak[j]={drift,prev,dist};
        }
        ++rows;
    }
    if(in.bad() || rows<2) throw std::runtime_error("Supply a reference pose and at least one later sample.");
    bool failed=false;
    std::cout<<std::fixed<<std::setprecision(4);
    for(size_t i=0;i<peak.size();++i) {
        const Peak& p=peak[i];
        bool changed=p.magnitude>limit;
        failed|=changed;
        std::cout<<"link "<<i<<"-"<<i+1<<"  "<<ref[i]<<" to "<<p.length
                 <<"  "<<p.magnitude<<"%  at "<<p.time<<(changed?"  CHECK":"")<<"\n";
    }
    return failed?1:0;
}

int main(int argc,char** argv) {
    try {
        if(argc>2) throw std::runtime_error("Usage: check_bones [--demo | allowed_percent] < samples.txt");
        if(argc==2 && std::string(argv[1])=="--demo") {
            // The two endpoint poses of a failed thumb pinch. Units are mm.
            std::stringstream sample;
            sample<<std::setprecision(16);
            for(int f : {320,357}) {
                const double h=(f==320)?.177:.831;
                sample<<f<<" -46 -18 51 "<<-54+35*h<<" "<<-22-23*h<<" "<<73+7*h
                      <<" "<<-56+62*h<<" "<<-26-14*h<<" "<<92+5*h<<"\n";
            }
            // The demo succeeds if the known bad interpolation is detected.
            return check(sample,1.0)==1 ? 0 : 1;
        }
        double limit=1.0;
        if(argc==2) {
            char* end=nullptr;
            limit=std::strtod(argv[1],&end);
            if(end==argv[1] || *end || !std::isfinite(limit) || limit<0)
                throw std::runtime_error("Expected a nonnegative percentage.");
        }
        return check(std::cin,limit);
    } catch(const std::exception& e) {
        std::cerr<<e.what()<<"\n";
        return 2;
    }
}
