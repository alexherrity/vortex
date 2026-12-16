// One controller on port 1. The cartridge owns every game state, including pause.
function installJoypad(){
 document.body.classList.add('touch');
 const pad=el('pad'),cross=el('cross'),sound=el('padSound');
 const buttons=new Map([...pad.querySelectorAll('[data-pad]')].map(b=>[Number(b.dataset.pad),b]));
 const fingers=new Map(),pressed=new Map(),timers=new Map();
 let emulator;
 const guide=el('guide');
 guide.disabled=true;
 el('info').before(el('back'));
 const power=document.createElement('button');
 power.id='power';power.disabled=true;
 power.textContent='Loading…';
 el('screen').appendChild(power);
 if(assets['2.png'])power.style.backgroundImage='url("'+local('2.png')+'")';
 pad.setAttribute('aria-busy','true');
 window.EJS_defaultOptions['virtual-gamepad']='disabled';
 window.EJS_onGameStart=()=>{
   emulator=window.EJS_emulator;
   power.disabled=false;power.textContent='▶ Tap to play';
   if(emulator.Module?.AL?.currentCtx?.audioCtx?.state==='running')ready();
   guide.disabled=sound.disabled=false;
   sound.textContent=emulator.muted?'Sound on':'Mute';
 };
 // Mobile WebKit may suspend OpenAL until the end of the first tap.
 function ready(){
   power.remove();pad.setAttribute('aria-busy','false');
 }
 function unlock(){
   if(!emulator)return;
   const audio=emulator?.Module?.AL?.currentCtx?.audioCtx;
   if(audio && (audio.state==='suspended'||audio.state==='interrupted'))audio.resume().then(ready).catch(()=>{});
   else if(power.isConnected)ready();
 }
 for(const type of ['touchend','pointerup','click'])document.addEventListener(type,unlock,{capture:true,passive:true});
 sound.onclick=()=>{
   emulator.setVolume(emulator.muted?(emulator.volume||.5):0);
   sound.textContent=emulator.muted?'Sound on':'Mute';
 };
 function send(id,value){
   emulator.gameManager.simulateInput(0,id,value);
   buttons.get(id).classList.toggle('held',!!value);
   if(value)pressed.set(id,performance.now());
   else pressed.delete(id);
 }
 function sync(){
   const wanted=new Set([...fingers.values()].flat());
   for(const id of wanted){
     clearTimeout(timers.get(id));timers.delete(id);
     if(!pressed.has(id))send(id,1);
   }
   for(const [id,since] of pressed){
     if(wanted.has(id)||timers.has(id))continue;
     // Keep a short tap visible to the next joypad poll. Never extend a direction into a turn.
     const wait=(id>=4&&id<=7&&[4,5,6,7].some(k=>wanted.has(k)))?0:50-(performance.now()-since);
     if(wait>0)timers.set(id,setTimeout(()=>{timers.delete(id);send(id,0)},wait));
     else send(id,0);
   }
 }
 function steer(e){
   const r=cross.getBoundingClientRect(),x=(e.clientX-r.left)/r.width-.5,y=(e.clientY-r.top)/r.height-.5;
   const keys=[];
   if(Math.abs(x)>Math.max(.075,Math.abs(y)*.42))keys.push(x<0?6:7);
   if(Math.abs(y)>Math.max(.075,Math.abs(x)*.42))keys.push(y<0?4:5);
   fingers.set(e.pointerId,keys);sync();
 }
 pad.onpointerdown=e=>{
   e.preventDefault();
   if(!emulator||power.isConnected||e.button!==0)return;
   const target=e.target.closest('#cross, #face, [data-pad]');
   if(!target)return;
   if(cross.contains(target)){
     cross.setPointerCapture(e.pointerId);steer(e);
   }else{
     const button=e.target.closest('[data-pad]');
     if(!button)return;
     button.setPointerCapture(e.pointerId);
     fingers.set(e.pointerId,[Number(button.dataset.pad)]);sync();
   }
 };
 cross.onpointermove=e=>{if(fingers.has(e.pointerId))steer(e)};
 pad.onpointerup=pad.onpointercancel=pad.onlostpointercapture=e=>{if(fingers.delete(e.pointerId))sync()};
 pad.oncontextmenu=e=>e.preventDefault();
 function release(){
   fingers.clear();timers.forEach(clearTimeout);timers.clear();
   for(const id of pressed.keys())send(id,0);
 }
 window.addEventListener('blur',release);
 window.addEventListener('pagehide',release);
 window.addEventListener('orientationchange',release);
 document.addEventListener('visibilitychange',()=>{if(document.hidden)release()});
 guide.onclick=()=>{
   release();emulator.pause();
   document.body.classList.add('reading');window.scrollTo(0,0);
 };
 el('back').onclick=()=>{
   el('lesson').open=false;
   document.body.classList.remove('reading');window.scrollTo(0,0);
   emulator.handleResize();emulator.play();
   emulator.elements.parent.focus({preventScroll:true});
 };
}
