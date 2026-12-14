"""Export work/timeline.json as output/timeline.fcpxml, linked to the original rushes.

Usage: python export_fcpxml.py <project_dir>
Import in DaVinci Resolve with File > Import > Timeline. Burned-in titles and the
logo are not included: the timeline carries the cuts and the audio edit only.
"""
import sys
from pathlib import Path
from urllib.parse import quote
from xml.dom import minidom
from xml.etree import ElementTree as ET

from common import probe_duration, project_paths, read_json


def rational(frames, fps):
    return f"{int(frames)}/{fps}s"


def seconds(value, fps):
    return rational(round(value * fps), fps)


def main():
    root, project_file, work = project_paths(sys.argv[1])
    project = read_json(project_file)
    timeline = read_json(work / "timeline.json")
    fps = timeline["fps"]

    fcpxml = ET.Element("fcpxml", version="1.9")
    resources = ET.SubElement(fcpxml, "resources")
    ET.SubElement(resources, "format", id="r0", name=f"FFVideoFormat1080p{fps}",
                  frameDuration=f"1/{fps}s", width="1920", height="1080")
    ids = {}

    def asset_id(path, video):
        if path not in ids:
            ids[path] = f"r{len(ids) + 1}"
            attrs = {"id": ids[path], "name": Path(path).stem,
                     "src": "file:///" + quote(Path(path).as_posix(), safe="/:"),
                     "start": "0s", "duration": seconds(probe_duration(path), fps),
                     "hasAudio": "1", "audioSources": "1", "audioChannels": "2"}
            if video:
                attrs.update(hasVideo="1", format="r0")
            ET.SubElement(resources, "asset", attrs)
        return ids[path]

    library = ET.SubElement(fcpxml, "library")
    event = ET.SubElement(library, "event", name="Montage interview")
    project_node = ET.SubElement(event, "project", name=root.name)
    sequence = ET.SubElement(project_node, "sequence", format="r0",
                             duration=rational(timeline["frames"], fps), tcStart="0s",
                             tcFormat="NDF", audioLayout="stereo", audioRate="48k")
    spine = ET.SubElement(sequence, "spine")
    audio_parts = timeline["audio"]
    for shot in timeline["video"]:
        clip = ET.SubElement(spine, "asset-clip", {
            "ref": asset_id(shot["path"], True), "name": shot["cam"],
            "offset": rational(shot["program_frame"], fps),
            "start": seconds(shot["in"], fps), "duration": rational(shot["frames"], fps),
            "format": "r0", "srcEnable": "video" if shot["kind"] == "cam" else "all"})
        for part in audio_parts:
            if part["kind"] != "speech" or part.get("_done"):
                continue
            end = part["program_frame"] + part["frames"]
            if part["program_frame"] <= shot["program_frame"] < end:
                part["_done"] = True
                ET.SubElement(clip, "asset-clip", {
                    "ref": asset_id(project["audio_master"], False), "name": "audio master", "lane": "-1",
                    "offset": seconds(shot["in"] + (part["program_frame"] - shot["program_frame"]) / fps, fps),
                    "start": seconds(part["master_in"], fps), "duration": rational(part["frames"], fps),
                    "srcEnable": "audio"})
    pretty = minidom.parseString(ET.tostring(fcpxml, encoding="utf-8")).toprettyxml(indent="  ", encoding="UTF-8")
    out = root / "output" / "timeline.fcpxml"
    out.parent.mkdir(exist_ok=True)
    out.write_bytes(pretty.replace(b'<?xml version="1.0" encoding="UTF-8"?>',
                                   b'<?xml version="1.0" encoding="UTF-8"?>\n<!DOCTYPE fcpxml>', 1))
    ET.parse(out)
    print("wrote", out)


if __name__ == "__main__":
    main()
