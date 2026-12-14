# Scarlet tools and their local equivalents

`V` is `python scripts/vedit.py`. Filter values are starting points; judge them on the footage.

| Guide says | Do this |
|---|---|
| `timeline_transcript`, `transcript_get`, `transcript_search` | `V words`, then read or search the text file |
| `dialogue_scan` | `V silences` next to the transcript |
| `timeline_first_cut`, `timeline_propose`, `rippleDelete`, `timeline_get` | Edit `edl.json`, then `V cut` |
| `timeline_join_audit`, `dialogue_check_join` | `V joins`, plus a transcript of the cut |
| `frame_contact_sheet`, `media_frame`, `timeline_frame`, `timeline_at`, `graphic_get`, `watch_video` | `V sheet` (`--start --end --count`), then look at the image |
| `mix_loudness`, `media_profile` | `V loudness`, with `--start --end` for one passage |
| `lip_sync`, `audio_sync`, `timeline_sync_multicam` | `montage-interview/scripts/sync.py` aligns recordings by sound. Lip sync itself: compare frames with hard consonants (p, b, m), and say it is a visual estimate |
| `multicam_analyze`, `timeline_switch_cameras` | `montage-interview` (`speakers.py`, `timeline.py`) |
| `faces` | OpenCV face detection on sampled frames; use the median position over the shot |
| `timeline_framing`, `/punch-in` | `crop=iw/1.1:ih/1.1:X:Y,scale=W:H` for a step; `zoompan` for a move |
| `timeline_picture_sync` | `-itsoffset` on one input, once the offset is measured |
| `timeline_crossfade_audio` | Already handled by the fades in `V cut`; `acrossfade` for longer blends |
| `image_generate` | An image tool, only if the user wants generated pictures; never as evidence |
| `asset_add`, `captions_import_srt`, `style_guide_media_import`, `style_guide_sound_import` | Use the file the user supplied as an ffmpeg input |
| `notes_list`, `project_get` | The user's message and the project folder |
| `music_beats` | `librosa.beat.beat_track` if installed; otherwise ask for the tempo and first downbeat |
| `voiceCleanup`, `denoise`, `deesser`, `expander` | The `video-cleanup` skill if available; else `highpass=f=80`, light `afftdn=nr=8`, `deesser`, `agate` |
| `duckUnderSpeech` | `sidechaincompress` with the voice as the key, or `volume` with timed expressions |
| `splitJoin` (J/L cuts) | Render picture and sound from two lists whose join times differ by 0.25 s or so, with equal total length |
| `captions_generate`, `transcript_fix` | Correct the words, write ASS or SRT, burn with `subtitles=` |
| `graphic_render`, `style_guide_get` | `hyperframes` if available, else a transparent PNG or MOV with `overlay` |
| `color`, `lut_create`, `fromLog` | `eq`, `colorbalance`, `curves`, `lut3d=file.cube` |
| `timeline_transition` | `xfade` with `acrossfade` |
| `web_capture`, `web_image`, `web_video` | Browser or download tools, only with the user's go-ahead. Keep source and licence |
| `screen_text`, `screen_reading`, `screen_motion`, `screen_area` | Look at frames; ffmpeg `select='gt(scene,0.1)'` finds changes |
| `version_create` (mixes) | A separate EDL and output file per version |
| `todo` markers, `reviewGroup`, `edit_flag`, "Needs review" | List them in the reply with times |
| Active style, `@style` | The project's brand file, or ask |

Vertical from 16:9: `crop=ih*9/16:ih:X:0,scale=1080:1920`, with X taken from the face position.
Loudness: two-pass `loudnorm`, feeding the measured values into the second pass, so dynamics survive.
