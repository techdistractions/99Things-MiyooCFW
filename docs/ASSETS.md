# Asset maintenance

Normal builds use the committed headers and ADPCM streams. The PNG sheets and selected SVG sources are included for editing and inspection. Legacy ICONIC data is deliberately retained for exact replay of older records.

The development generators are retained for reference. They are not a single repeatable regeneration pipeline: some expect the original upstream ZIP archives in the parent directory, and `compress_music.py` is a one-time migration script for the old PCM header. Do not run it on the current header. Original WAV, OGG and PCM masters are excluded from this clean snapshot; retain the cumulative P034 archive privately for those inputs. Python asset utilities may require Pillow, NumPy, SciPy, CairoSVG and FFmpeg. The host ADPCM test requires original PCM masters and a C compiler with libm.
