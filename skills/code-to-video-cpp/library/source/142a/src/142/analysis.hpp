#pragma once
#include "science.hpp"
#include <complex>

// A generated test signal only. No sound is written to the film.
// Both legs of the U slide add to the effective acoustic path.
inline float extension(float frame){
    return 2.347f*(.054f+.34f*(1-ease(frame,-68,-9))
                    +.946f*(ease(frame,6,60)-ease(frame,71,126)));
}
struct Spectra {
    static constexpr int rate=8192, fftSize=2048, window=512, count=434;
    static constexpr int memory=68;
    using Band=array<float,count>;
    using C=std::complex<float>;
    using Transform=array<C,fftSize>;
    array<Band,144+memory> frames;
    static void fft(Transform &s){
        for(int i=1,j=0;i<fftSize;i++){
            int bit=fftSize>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;
            if(i<j)std::swap(s[i],s[j]);
        }
        for(int n=2;n<=fftSize;n*=2){
            C angle=std::polar(1.f,-2*PI/n);
            for(int i=0;i<fftSize;i+=n){
                C w=1;
                for(int k=0;k<n/2;k++){
                    C u=s[i+k],v=w*s[i+k+n/2];
                    s[i+k]=u+v;s[i+k+n/2]=u-v;w*=angle;
                }
            }
        }
    }
    Spectra(){
        const int samples=(memory+146)*rate/24+window;
        vector<float> signal(samples);
        double phase=0;
        for(int n=0;n<samples;n++){
            float t=(n-window/2)*24.f/rate-memory;
            float L=14.194f+2*extension(t);
            float f=209.f*(14.194f/L)*(1+.0031f*sinf(t*1.16f));
            phase+=2*double(PI)*f/rate;
            float y=0;
            for(int j=1;j<=9;j++){
                float partial=1.f/(1+.197f*sq(float(j-1)))*(.862f+.132f*sinf(.139f*t+.831f*j));
                y+=sinf(float(phase*j+.147*j*j))*partial;
            }
            signal[n]=y*(.948f+.147f*sinf(.094f*t)+.068f*sinf(.205f*t))+.009f*(random01(n)-.5f);
        }
        for(int t=0;t<144+memory;t++){
            Transform block={};
            for(int j=0;j<window;j++){
                float hann=.5f-.5f*cosf(2*PI*j/window);
                block[j]=signal[t*rate/24+j]*hann;
            }
            fft(block);
            for(int k=0;k<count;k++)frames[t][k]=log1pf(23.f*std::abs(block[k])*(4.f/window))/logf(24.f);
        }
    }
    float at(int bin,float t)const{
        float u=clamp(t+memory,0.f,float(frames.size())-1.0001f);
        return lerp1(frames[int(u)][bin],frames[int(u)+1][bin],frac(u));
    }
};
