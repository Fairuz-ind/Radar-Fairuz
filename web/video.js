const VID=(()=>{
 const v=$('vEl'),pv=$('vPrev'),pc=pv.getContext('2d'),sm=document.createElement('canvas');sm.width=128;sm.height=64;
 const sc=sm.getContext('2d',{willReadFrequently:true});pv.width=128*3;pv.height=64*3;
 let url=null,jalan=false,tLast=0,nKirim=0,tHit=0,fpsNyata=0,raf=0;const pak=new Uint8Array(1024),bit=new Uint8Array(8192);
 const opt={fps:15,mode:1,dith:0,terang:0,kontras:1.2,balik:false,ulang:true};
 const BAYER=[0,32,8,40,2,34,10,42,48,16,56,24,50,18,58,26,12,44,4,36,14,46,6,38,60,28,52,20,62,30,54,22,3,35,11,43,1,33,9,41,51,19,59,27,49,17,57,25,15,47,7,39,13,45,5,37,63,31,55,23,61,29,53,21];
 function proses(){
  const W=128,H=64,vw=v.videoWidth||16,vh=v.videoHeight||9;sc.fillStyle='#000';sc.fillRect(0,0,W,H);
  let dw=W,dh=H,dx=0,dy=0;const r=vw/vh,R=W/H;
  if(opt.mode===1){if(r>R){dh=W/r;dy=(H-dh)/2}else{dw=H*r;dx=(W-dw)/2}}
  else if(opt.mode===2){if(r>R){dw=H*r;dx=(W-dw)/2}else{dh=W/r;dy=(H-dh)/2}}
  sc.drawImage(v,dx,dy,dw,dh);
  const px=sc.getImageData(0,0,W,H).data,g=new Float32Array(W*H);
  for(let i=0;i<W*H;i++){let y=(px[i*4]*.299+px[i*4+1]*.587+px[i*4+2]*.114)/255;y=(y-.5)*opt.kontras+.5+opt.terang;g[i]=y<0?0:y>1?1:y}
  if(opt.dith===0){for(let y=0;y<H;y++)for(let x=0;x<W;x++){const i=y*W+x,o=g[i],n=o>=.5?1:0,e=o-n;bit[i]=n;
    if(x+1<W)g[i+1]+=e*7/16;if(y+1<H){if(x>0)g[i+W-1]+=e*3/16;g[i+W]+=e*5/16;if(x+1<W)g[i+W+1]+=e/16}}}
  else if(opt.dith===1){for(let y=0;y<H;y++)for(let x=0;x<W;x++){const i=y*W+x;bit[i]=g[i]*64>BAYER[(y%8)*8+x%8]+.5?1:0}}
  else for(let i=0;i<W*H;i++)bit[i]=g[i]>=.5?1:0;
  if(opt.balik)for(let i=0;i<W*H;i++)bit[i]^=1;
  pak.fill(0);for(let y=0;y<H;y++)for(let x=0;x<W;x++)if(bit[y*W+x])pak[x+(y>>3)*W]|=1<<(y&7);
  pc.fillStyle='#020305';pc.fillRect(0,0,pv.width,pv.height);pc.fillStyle='#aee6ff';
  for(let y=0;y<H;y++)for(let x=0;x<W;x++)if(bit[y*W+x])pc.fillRect(x*3,y*3,2,2);
  MATA.video(bit)}
 function loop(t){raf=requestAnimationFrame(loop);if(!jalan)return;if(t-tLast<1000/opt.fps-2)return;tLast=t;
  if(v.ended){if(opt.ulang){v.currentTime=0;v.play().catch(()=>{})}else{berhenti();return}}
  proses();
  if(!demo&&ws&&ws.readyState===1&&ws.bufferedAmount<4096){ws.send(pak);nKirim++}else if(demo)nKirim++;
  if(t-tHit>1000){fpsNyata=nKirim;nKirim=0;tHit=t;$('vInfo').textContent=(demo?'Mode demo: hanya pratinjau · ':'Terkirim ke OLED · ')+fpsNyata+' fps · '+fmt(v.currentTime)+' / '+fmt(v.duration)}}
 const fmt=s=>isFinite(s)?Math.floor(s/60)+':'+String(Math.floor(s%60)).padStart(2,'0'):'--:--';
 function mulai(){if(!url)return;v.muted=!$('vSuara').checked;v.play().then(()=>{jalan=true;$('vPlay').textContent='❚❚ JEDA';$('vPlay').classList.add('on')}).catch(()=>{v.muted=true;v.play().then(()=>{jalan=true;$('vPlay').textContent='❚❚ JEDA'})})}
 function berhenti(){jalan=false;v.pause();$('vPlay').textContent='▶ PUTAR';$('vPlay').classList.remove('on')}
 $('vFile').onchange=e=>{const f=e.target.files[0];if(!f)return;if(url)URL.revokeObjectURL(url);url=URL.createObjectURL(f);v.src=url;$('vNama').textContent=f.name;
  v.onloadeddata=()=>{proses();mulai()};v.onerror=()=>toast('!','Video tidak bisa dibuka','coba format MP4')};
 $('vPlay').onclick=()=>jalan?berhenti():mulai();
 $('vStop').onclick=()=>{berhenti();v.currentTime=0;if(!demo&&ws&&ws.readyState===1)kirim('vstop')};
 $('vSuara').onchange=()=>v.muted=!$('vSuara').checked;
 document.querySelectorAll('#vSheet [data-vo]').forEach(b=>b.onclick=()=>{const k=b.dataset.vo,val=+b.dataset.v;opt[k]=val;
  document.querySelectorAll(`#vSheet [data-vo="${k}"]`).forEach(x=>x.classList.toggle('on',x===b));if(!jalan&&url)proses()});
 for(const[id,k,f]of[['vTerang','terang',v=>v/100],['vKontras','kontras',v=>v/100]])$(id).oninput=e=>{opt[k]=f(+e.target.value);if(!jalan&&url)proses()};
 $('vBalik').onchange=e=>{opt.balik=e.target.checked;if(!jalan&&url)proses()};
 $('vUlang').onchange=e=>opt.ulang=e.target.checked;
 $('bVideo').onclick=()=>{$('vSheet').classList.add('buka');suara('klik')};
 $('vTutup').onclick=()=>$('vSheet').classList.remove('buka');
 raf=requestAnimationFrame(loop);
 return{berhenti}
})();
