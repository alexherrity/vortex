"""Replay the recorded campaign in a stock Snes9x libretro core."""
import json
from pathlib import Path
import sys

if len(sys.argv)!=2 or not Path(sys.argv[1]).is_file():
    sys.exit('Set CORE to the path of a Snes9x libretro library.')
import core

movie=json.loads(Path('tests/replay.json').read_text())
try:
    assert core.sha==movie['sha256']
    assert core.ram, 'This check needs a core exposing system RAM for observation.'
    for length,buttons in movie['segments']:
        for _ in range(length):
            core.run(buttons)
            if core.frames>120:
                assert not any(core.read(a) for a in movie['zero']),core.frames
    result={key:core.read(addr) for key,addr in movie['watch'].items()}
    print(result)
    assert core.frames==80948 and result['states']==7 and result['completion']==60
    assert result['charts']>=277 and result['stars']>=5 and result['medals']==63
finally:
    core.finish()
