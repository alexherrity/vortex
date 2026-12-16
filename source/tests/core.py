"""Bare libretro frontend. No cheats, overrides, WRAM writes or special ROM."""
import os, ctypes as c, sys, struct, hashlib, zlib, json
from pathlib import Path
V,U,S,B,I=c.c_void_p,c.c_uint,c.c_size_t,c.c_bool,c.c_int16
class Game(c.Structure):
    _fields_=[('path',c.c_char_p),('data',V),('size',S),('meta',c.c_char_p)]
class Info(c.Structure):
    _fields_=[('name',c.c_char_p),('ver',c.c_char_p),('ext',c.c_char_p),('path',B),('block',B)]
core=sys.argv[1] if len(sys.argv)>1 else 'snes9x'
lib=c.CDLL(str(Path(sys.argv[1]).resolve()))
buttons='bystudlraxLR'
pad=frames=peak=fmt=0
import tempfile
savedir=tempfile.mkdtemp(dir='build').encode()
capture=None
callbacks=[]
def bind(name,*types):
    def cb(fun):
        proc=c.CFUNCTYPE(*types)(fun)
        callbacks.append(proc)
        getattr(lib,'retro_set_'+name)(proc)
        return proc
    return cb
@bind('environment',B,U,V)
def env(cmd,ptr):
    global fmt
    if cmd==10:
        fmt=c.cast(ptr,c.POINTER(U))[0]
        return True
    if cmd in (9,31):
        c.cast(ptr,c.POINTER(c.c_char_p))[0]=savedir
        return True
    if cmd==3:
        c.cast(ptr,c.POINTER(B))[0]=True
        return True
    return False
@bind('video_refresh',None,V,U,U,S)
def video(ptr,w,h,pitch):
    global img
    if ptr: img=w,h,pitch,c.string_at(ptr,pitch*h)
@bind('audio_sample',None,I,I)
def sample(l,r):
    global peak
    peak=max(peak,abs(l),abs(r))
@bind('audio_sample_batch',S,c.POINTER(I),S)
def batch(data,n):
    global peak
    if capture: capture.write(c.string_at(data,4*n))
    if n: peak=max(peak,abs(data[n]))
    return n
@bind('input_poll',None)
def poll(): pass
@bind('input_state',I,U,U,U,U)
def input_state(port,dev,index,k):
    return 0 if port or dev!=1 else pad if k==256 else (pad>>k)&1
lib.retro_init()
info=Info()
lib.retro_get_system_info(c.byref(info))
rom=Path(os.environ.get('STUDY_ROM','dist/worlds.sfc'))
data=rom.read_bytes()
sha=hashlib.sha256(data).hexdigest()
print(info.name,info.ver,sha,flush=True)
buf=c.create_string_buffer(data)
game=Game(bytes(rom.absolute()),None if info.path else c.addressof(buf),len(data),None)
lib.retro_load_game.restype=B
assert lib.retro_load_game(c.byref(game))
lib.retro_set_controller_port_device(0,1)
lib.retro_get_memory_data.restype=V
lib.retro_get_memory_size.restype=S
ram=lib.retro_get_memory_data(2)
def read(addr):
    return c.c_uint16.from_address(ram+addr).value
def run(keys='',n=1):
    global pad,frames
    pad=sum(1<<buttons.index(b) for b in keys)
    for _ in range(n):
        lib.retro_run()
        frames+=1
def snap(label):
    w,h,pitch,raw=img
    def chunk(tag,b):
        return struct.pack('>I',len(b))+tag+b+struct.pack('>I',zlib.crc32(tag+b))
    out=bytearray()
    for y in range(h):
        out.append(0)
        row=raw[y*pitch:(y+1)*pitch]
        if fmt==1:
            for i in range(0,w*4,4):out.extend(row[i:i+3][::-1])
        else:
            for x in memoryview(row).cast('H')[:w]:
                out.extend(((x>>(11 if fmt==2 else 10)&31)*255//31, (x>>5&(63 if fmt==2 else 31))*255//(63 if fmt==2 else 31), (x&31)*255//31))
    png=bytes.fromhex('89504e470d0a1a0a')+chunk(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(out))+chunk(b'IEND',b'')
    path=Path(os.environ.get('STUDY_EVIDENCE','build/captures'),sha[:12],core)
    path.mkdir(parents=True,exist_ok=True)
    (path/(label+'.png')).write_bytes(png)
def finish():
    print('frames',frames,'sample peak',peak,'WRAM',lib.retro_get_memory_size(2),'SRAM',lib.retro_get_memory_size(0))
    lib.retro_unload_game()
    lib.retro_deinit()
