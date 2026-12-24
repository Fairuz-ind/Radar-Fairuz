const MUSIK=(()=>{
 const el=$('mEl'),pv=$('mPrev'),pc=pv.getContext('2d'),sm=document.createElement('canvas');sm.width=128;sm.height=64;
 const g=sm.getContext('2d',{willReadFrequently:true});pv.width=384;pv.height=192;
 let ac=null,an=null,src=null,url=null,jalan=false,gaya=0,tL=0,puncak=new Float32Array(32),bassRata=0,kedip=0,goyang=0,tServo=0,arahServo=1;
 const bit=new Uint8Array(8192),pak=new Uint8Array(1024),fq=new Uint8Array(128),wf=new Uint8Array(256);
 function siap(){if(an)return;ac=new (window.AudioContext||window.webkitAudioContext)();src=ac.createMediaElementSource(el);an=ac.createAnalyser();an.fftSize=256;an.smoothingTimeConstant=.6;src.connect(an);an.connect(ac.destination)}
 function gambar(t){
  an.getByteFrequencyData(fq);an.getByteTimeDomainData(wf);const k=+$('mPeka').value/100;
  let bass=0;for(let i=1;i<6;i++)bass+=fq[i];bass=bass/5/255*k;bassRata=bassRata*.92+bass*.08;const hentak=bass>bassRata*1.25&&bass>.35;
  g.fillStyle='#000';g.fillRect(0,0,128,64);g.fillStyle='#fff';g.strokeStyle='#fff';
  if(gaya===0){
   goyang=goyang*.8+(hentak?1:0)*.2;const lompat=Math.min(10,bass*14),geser=Math.sin(t/300)*8;if(hentak&&Math.random()<.15)kedip=t;
   for(const s of[-1,1]){const cx=64+s*28+geser,cy=26-lompat,w=26+lompat*.8,h=Math.max(3,(28+lompat)*(t-kedip<120?.15:1));
    g.beginPath();g.roundRect?g.roundRect(cx-w/2,cy-h/2,w,h,6):g.rect(cx-w/2,cy-h/2,w,h);g.fill();
    if(h>10){g.fillStyle='#000';g.fillRect(cx-3+geser*.4,cy-2,6,6);g.fillStyle='#fff'}}
   for(let i=0;i<16;i++){let v=0;for(let j=i*3;j<i*3+3;j++)v+=fq[j+2];const hh=Math.min(14,v/3/255*16*k);g.fillRect(4+i*8,63-hh,5,hh)}
   if(hentak){g.font='bold 9px monospace';g.fillText('♪',4+Math.random()*110,10)}}
  else if(gaya===1){
   for(let i=0;i<32;i++){let v=(fq[i*2+1]+fq[i*2+2])/2/255*k;const hh=Math.min(60,v*62);puncak[i]=Math.max(puncak[i]-.8,hh);
    g.fillRect(i*4,64-hh,3,hh);g.fillRect(i*4,63-puncak[i]-2,3,1.5)}}
  else{
   g.lineWidth=2;g.beginPath();for(let i=0;i<128;i++){const v=(wf[i*2]-128)/128*k;const y=32+v*30;i?g.lineTo(i,y):g.moveTo(i,y)}g.stroke();
   const r=6+bass*22;g.lineWidth=1;g.beginPath();g.arc(64,32,r,0,7);g.stroke()}
  const px=g.getImageData(0,0,128,64).data;for(let i=0;i<8192;i++)bit[i]=px[i*4]>100?1:0;
  pak.fill(0);for(let y=0;y<64;y++)for(let x=0;x<128;x++)if(bit[y*128+x])pak[x+(y>>3)*128]|=1<<(y&7);
  pc.fillStyle='#020305';pc.fillRect(0,0,384,192);pc.fillStyle='#aee6ff';for(let y=0;y<64;y++)for(let x=0;x<128;x++)if(bit[y*128+x])pc.fillRect(x*3,y*3,2,2);
  MATA.video(bit,'Musik');
  if(!demo&&ws&&ws.readyState===1&&ws.bufferedAmount<4096)ws.send(pak);
  if($('mLed').checked&&hentak&&t-tServo>350){tServo=t;arahServo=-arahServo;kirim('man:'+(90+arahServo*12))}
  $('mInfo').textContent=(demo?'Mode demo: hanya pratinjau · ':'Tampil di OLED · ')+fmt(el.currentTime)+' / '+fmt(el.duration)}
 const fmt=s=>isFinite(s)?Math.floor(s/60)+':'+String(Math.floor(s%60)).padStart(2,'0'):'--:--';
 function loop(t){requestAnimationFrame(loop);if(!jalan||t-tL<50)return;tL=t;gambar(t)}
 function putar(){if(!url)return;try{siap();ac.resume()}catch(e){}el.play().then(()=>{jalan=true;$('mPlay').textContent='❚❚ JEDA';$('mPlay').classList.add('on')}).catch(()=>toast('!','Lagu tidak bisa diputar','coba file MP3'))}
 function jeda(){jalan=false;el.pause();$('mPlay').textContent='▶ PUTAR';$('mPlay').classList.remove('on')}
 $('mFile').onchange=e=>{const f=e.target.files[0];if(!f)return;if(url)URL.revokeObjectURL(url);url=URL.createObjectURL(f);el.src=url;$('mNama').textContent=f.name;putar()};
 $('mPlay').onclick=()=>jalan?jeda():putar();
 $('mStop').onclick=()=>{jeda();el.currentTime=0;if(!demo&&ws&&ws.readyState===1){kirim('vstop');if($('mLed').checked)kirim('man:90')}};
 el.onended=()=>{jeda();if(!demo)kirim('vstop')};
 $('mGaya').onclick=e=>{const b=e.target.closest('[data-g]');if(!b)return;gaya=+b.dataset.g;$('mGaya').querySelectorAll('button').forEach(x=>x.classList.toggle('on',x===b))};
 $('fMusik').onclick=()=>{$('mSheet').classList.add('buka');suara('klik')};
 $('mTutup').onclick=()=>$('mSheet').classList.remove('buka');
 requestAnimationFrame(loop);return{}
})();

if(/; wv\)|Version\/[\d.]+ Chrome\/[\d.]+ Mobile Safari/.test(navigator.userAgent)&&/Android/.test(navigator.userAgent))document.body.classList.add('wv');
$('wvSalin').onclick=()=>{try{const ip=(C&&C.ip)||'192.168.4.1';navigator.clipboard.writeText('http://'+ip);toast('📋','Alamat disalin','http://'+ip+' — tempel di Chrome')}catch(e){toast('!','Ketik saja','192.168.4.1 di Chrome')}};
