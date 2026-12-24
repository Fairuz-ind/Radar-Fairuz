const MATA=(()=>{
 const W_EKS=[[32,32,34,0,0,0,10,10,10,10],[28,32,34,0,0,0,10,11,10,11],[32,32,34,0,16,0,24,26,10,4],[34,38,36,0,0,0,4,2,4,2],
  [32,22,38,0,10,10,22,24,22,24],[32,32,34,0,0,0,6,8,9,11],[36,26,37,1,0,0,10,10,10,10]];
 const NAMA=['Santai','Melirik','Curiga','Kaget','Mengantuk','Senang','SANGAR!'];
 const off=document.createElement('canvas');off.width=128;off.height=64;const o=off.getContext('2d',{willReadFrequently:true});
 const cv=$('eyeCv'),c=cv.getContext('2d');const SK=3;cv.width=128*SK;cv.height=64*SK;
 const P=(v,k,cc)=>({v,vel:0,t:v,k,c:cc,step(dt){for(let i=0;i<4;i++){const a=this.k*(this.t-this.v)-this.c*this.vel;this.vel+=a*dt/4;this.v+=this.vel*dt/4}return this.v}});
 const pOx=P(0,260,13),pOy=P(0,200,11),pSx=P(1,320,10),pSy=P(1,320,10),pGx=P(0,520,20),pGy=P(0,520,20),pKm=P(0,120,16);
 let wj=W_EKS[5].slice(),ex=5,eg=0,exT=now(),sudutN=0,kedipT=-1e9,kedipNext=now()+2500,lihatNext=0,lx=0,ly=0,last=0,fase=0,tL=0;
 let msg='',msgT=0,msgLama=0,vBit=null,vT=0;
 const ke=(a,b,t)=>a+(b-a)*t, bt=(v,a,b)=>v<a?a:v>b?b:v;
 function poly(p,col){o.fillStyle=col;o.beginPath();o.moveTo(p[0],p[1]);for(let i=2;i<p.length;i+=2)o.lineTo(p[i],p[i+1]);o.closePath();o.fill()}
 function rr(x,y,w,h,r,fill=true){r=Math.max(.5,r);o.beginPath();o.moveTo(x+r,y);o.arcTo(x+w,y,x+w,y+h,r);o.arcTo(x+w,y+h,x,y+h,r);o.arcTo(x,y+h,x,y,r);o.arcTo(x,y,x+w,y,r);o.closePath();fill?o.fill():o.stroke()}
 function garis(x0,y0,x1,y1,w){o.strokeStyle='#fff';o.lineWidth=w;o.beginPath();o.moveTo(x0,y0);o.lineTo(x1,y1);o.stroke()}
 function bintang(x,y,r){poly([x,y-r,x+r/3,y-r/3,x+r,y,x+r/3,y+r/3,x,y+r,x-r/3,y+r/3,x-r,y,x-r/3,y-r/3],'#fff')}
 let fxNama='';const FXN=['','Tahun Baru','Sapaan','Mode horor','Diretas!','Ikut tangan','Lagu 8-bit','Pameran'];
 function set(e,g,fx){fxNama=g===5?FXN[fx]||'Fitur':'';if(g===3||g===4||g===5)g=0;if(e!==ex){const lama=ex;ex=e;exT=now();if(e===3||(lama===4&&e!==4)){pSx.v=1.35;pSy.v=1.4;pOy.v=-6}}eg=g}
 function pesan(m){msg=m.slice(0,60);msgT=now();msgLama=900+(118+msg.length*12)/55*1000*3+700}
 function nk(t){const d=t-kedipT;if(d<70)return d/70;if(d<100)return 1;if(d<240)return 1-(d-100)/140;return 0}
 function draw(t){
  const dt=tL?bt((t-tL)/1000,.005,.08):.033;tL=t;
  const marah=ex===6,psn=msg&&t-msgT<msgLama&&!marah,ts=(t-exT)/1000,napas=Math.sin(t/1000*2.1),rel=bt((S.ta-S.a)*1.2,-12,12);
  const tg=W_EKS[ex];for(let i=0;i<10;i++)wj[i]+=(tg[i]-wj[i])*(marah?.3:.25);
  sudutN+=((marah?(eg?10:8):0)-sudutN)*.3;
  if(t>lihatNext){lihatNext=t+1100+Math.random()*2200;const L=[[-12,0],[10,-4],[0,0],[12,2],[-8,-5],[0,0]][Math.floor(Math.random()*6)];lx=L[0];ly=L[1]}
  pOx.t=0;pOy.t=0;pSx.t=1;pSy.t=1;pKm.t=psn?1:0;let gx=0,gy=0,pup=1,sy2=0,jx=0,jy=0,wink=false,uap=false;
  if(ex===0){pSy.t=1+.04*napas;const sap=S.st==='MENYAPU'||S.st==='MEREKAM LATAR';
   if(sap){pOx.t=(S._dir||1)*6+lx*.4;pOy.t=ly*.5+.8*napas}else{pOx.t=lx;pOy.t=ly+.8*napas}gx=pOx.t*.9;gy=(pOy.t-.8*napas)*1.4;
   if(psn){pOx.t=0;pOy.t=2;gx=0;gy=6}}
  if(ex===1){pOx.t=rel;gx=rel*1.1}
  if(ex===2){pOx.t=12*Math.sin(ts*2.4);pOy.t=-1;gx=pOx.t*1.1;sy2=2*Math.sin(ts*6)}
  if(ex===3){pup=.6;sy2=-3*Math.abs(Math.sin(ts*9))*Math.max(0,1-ts)}
  if(ex===4){pOy.t=Math.min(6,ts*3);gy=4;sy2=2*Math.sin(ts*3);const m=ts%7;uap=m>.4&&m<1.4}
  if(ex===5){wink=ts>.25;pOy.t=-6*Math.abs(Math.sin(ts*7))*Math.max(0,1-ts/2.2)-1;pSy.t=1+.08*Math.sin(ts*14);sy2=ts*5;gy=4}
  if(marah){if(ts>.5){jx=Math.floor(Math.random()*3)-1;jy=Math.floor(Math.random()*3)-1;pSy.t=1+.05*Math.sin(ts*18)}if(S.lk)pOx.t=rel*.8;gx=pOx.t*.8;gy=2}
  if(eg===1)jx=(fase++%2)?2:-2;
  pGx.t=gx;pGy.t=gy;const ox=pOx.step(dt),oy=pOy.step(dt),sx=pSx.step(dt),sy=pSy.step(dt),gxv=pGx.step(dt),gyv=pGy.step(dt),k=bt(pKm.step(dt),0,1);
  if(t>kedipNext){if(!marah)kedipT=t;kedipNext=t+2000+Math.random()*4000;if(Math.random()<.2)kedipNext=t+260}
  let kd=nk(t);if(ex===4)kd=Math.max(kd,Math.min(.75,.2+ts*.2)+.1*Math.sin(t/1000*2.2));
  const A=wj[3];
  o.clearRect(0,0,128,64);o.lineCap='round';
  for(const s of[-1,1]){
   const cx=ke(s<0?36:92,64+s*16,k)+ox+jx,cy=ke(wj[2],10,k)+oy+jy,w=wj[0]*sx*ke(1,.42,k),h=wj[1]*sy*ke(1,.42,k),lid=(s<0?wj[4]:wj[5])*ke(1,.4,k),y0=cy-h/2,y1=cy+h/2;
   if(wink&&s>0){o.strokeStyle='#fff';o.lineWidth=5;o.beginPath();o.arc(cx,cy+4,14,200*D2R,340*D2R);o.stroke()}
   else{o.fillStyle='#fff';rr(cx-w/2,y0,w,h,Math.min(7,h/2,w/2));
    if(lid>.5){o.fillStyle='#000';o.fillRect(cx-w/2-2,y0-2,w+4,lid+2)}
    if(A>.02){const x0=cx-w/2-5,x1=cx+w/2+5,yt=ke(y0-2,10+oy+jy,A),yi=ke(y0-2,40+oy+jy,A);
     poly(s<0?[x0,yt-8,x1,yt-8,x1,yi,x0,yt]:[x0,yt-8,x1,yt-8,x1,yt,x0,yi],'#000');o.fillStyle='#000';o.fillRect(x0,y1-7*A,x1-x0,7*A+3)}
    if(A<.3&&k<.5){const ps=Math.max(4,7*pup),mx=w/2-ps/2-4,my=h/2-ps/2-4,px=cx+bt(gxv,-mx,mx),py=cy+bt(gyv,-my,my);
     o.fillStyle='#000';rr(px-ps/2,py-ps/2,ps,ps,2);o.fillStyle='#fff';o.fillRect(px+ps/2-3,py-ps/2+1,2,2)}
    if(kd>.01){const ya=y0-3+(h*.86+3)*kd,yb=y1+2-(h*.14+2)*kd;o.fillStyle='#000';o.fillRect(cx-w/2-3,y0-6,w+6,ya-y0+6);o.fillRect(cx-w/2-3,yb,w+6,y1+4-yb);
     if(kd>.85)garis(cx-w/2+2,(ya+yb)/2,cx+w/2-2,(ya+yb)/2,2)}}
   if(k<.6){const bo=s<0?wj[6]:wj[8],bi=s<0?wj[7]:wj[9],th=5+2*A,boa=ke(bo,8,A)+oy+jy+2*kd,bia=ke(bi,24,A)+oy+jy+2*kd,xo=cx+s*(w/2+3),xi=cx-s*(w/2+1);
    poly([xo,boa,xi,bia,xi,bia+th,xo,boa+th],'#fff')}}
  const mx=ox,my=oy;o.fillStyle='#fff';o.font='bold 15px monospace';
  if(k<.3&&t-exT>120){
   if(ex===0){garis(58+mx,55+my,68+mx,55+my,2);garis(68+mx,54+my,71+mx,52+my,2)}
   if(ex===1)garis(52+mx,56+my,62+mx,55+my,2);
   if(ex===2){garis(58+mx,56+my,70+mx,54+my,2);o.fillText('?',115,40+sy2)}
   if(ex===3){o.strokeStyle='#fff';o.lineWidth=2;o.beginPath();o.arc(64+mx,57+my,3+sy*2,0,7);o.stroke();o.fillText('!',59,13+sy2)}
   if(ex===4){if(uap){o.beginPath();o.arc(64+mx,55+my,6,0,7);o.fill();o.fillStyle='#000';o.beginPath();o.arc(64+mx,55+my,3,0,7);o.fill();o.fillStyle='#fff'}else garis(58+mx,56+my,70+mx,56+my,2);
    o.font='9px monospace';o.fillText('z',106,14+sy2);o.fillText('Z',114,Math.max(8,9+sy2*1.3))}
   if(ex===5){o.beginPath();o.ellipse(64+mx,53+my,10,7,0,0,Math.PI);o.fill();bintang(118,9,4+3*Math.abs(Math.sin(sy2)));bintang(10,10,2+2*Math.abs(Math.sin(sy2)))}
   if(marah&&A>.6){for(const dx of[-1,1])for(const dy of[-1,1]){const x=64+jx+dx*4,y=10+jy+dy*4;garis(x,y,x+dx*4,y,2);garis(x,y,x,y+dy*4,2)}
    for(const y of[22,34]){garis(4,y,7,y+3,1);garis(7,y+3,4,y+6,1);garis(123,y,120,y+3,1);garis(120,y+3,123,y+6,1)}}}
  const n=Math.round(sudutN);if(n>=1){o.fillStyle='#fff';for(const[x,y,dx,dy]of[[2,2,1,1],[125,2,-1,1],[2,61,1,-1],[125,61,-1,-1]]){o.fillRect(Math.min(x,x+n*dx),y,n+1,1);o.fillRect(x,Math.min(y,y+(n-2)*dy),1,Math.max(1,n-2)+1)}}
  if(k>.05&&msg){const by=ke(64,24,k),tp=(t-msgT)/1000-.8,lb=118+msg.length*12,gs=tp>0?Math.floor(tp*55)%lb:0;
   o.font='bold 16px monospace';o.fillStyle='#fff';o.fillText(msg,123-gs,by+27);o.fillStyle='#000';o.fillRect(0,by,4,40);o.fillRect(124,by,4,40);
   o.strokeStyle='#fff';o.lineWidth=1;rr(2.5,by+.5,123,37,6,false)}
  const d=o.getImageData(0,0,128,64).data,inv=eg===2&&C&&C.v.ok&&Math.floor((t-exT)/250)%2===0,mati=C&&C.v.om===0;
  c.fillStyle='#020305';c.fillRect(0,0,cv.width,cv.height);c.fillStyle=marah?'#ff8ea0':'#aee6ff';c.globalAlpha=mati?.15:1;
  for(let y=0;y<64;y++)for(let x=0;x<128;x++){const i=(y*128+x)*4,on=d[i+3]>110&&d[i]>110;if(on!==inv)c.fillRect(x*SK,y*SK,SK-1,SK-1)}
  c.globalAlpha=1;$('eyeCard').classList.toggle('marah',marah);
  if(fxNama){c.fillStyle='#020305';c.fillRect(0,0,cv.width,cv.height);c.fillStyle='#aee6ff';c.font=`bold ${cv.height/4}px monospace`;c.textAlign='center';c.fillText(fxNama,cv.width/2,cv.height*.6);c.textAlign='start'}
  $('eyeTx').textContent=fxNama?fxNama:mati?'Layar mati':psn?'Menampilkan pesan':marah?(eg===2?'MENGUNCI!':eg===1?'MEMUNCAK!':NAMA[6]):NAMA[ex]}
 function gambarVideo(){c.fillStyle='#020305';c.fillRect(0,0,cv.width,cv.height);c.fillStyle='#aee6ff';
  for(let y=0;y<64;y++)for(let x=0;x<128;x++)if(vBit[y*128+x])c.fillRect(x*SK,y*SK,SK-1,SK-1);$('eyeCard').classList.remove('marah');$('eyeTx').textContent=vLabel}
 let vLabel='Memutar video';function video(b,l){vBit=b;vT=now();vLabel=l?'Memutar '+l.toLowerCase():'Memutar video'}
 function tick(t){if(page==='radar'&&t-last>33){last=t;if(vBit&&t-vT<1500&&eg!==2)gambarVideo();else draw(t)}}
 return{set,tick,pesan,video};
})();
$('bSapa').onclick=()=>{kirim('sapa');suara('klik');buzz(15)};
document.querySelectorAll('#eyePick span').forEach(b=>b.onclick=()=>{let v=+b.dataset.e;kirim('eks:'+v);
 document.querySelectorAll('#eyePick span').forEach(x=>x.classList.toggle('on',x===b));setTimeout(()=>b.classList.remove('on'),5000);suara('klik');buzz(10)});
function kirimPesan(t){t=(t||'').normalize('NFKD').replace(/[^\x20-\x7e]/g,'').trim().slice(0,60);if(!t){toast('!','Pesan kosong','Emoji & huruf khusus tidak bisa tampil di OLED');return}
 kirim('msg:'+t);suara('klik');buzz(15)}
$('bMsg').onclick=()=>kirimPesan($('iMsg').value);
$('iMsg').addEventListener('keydown',e=>{if(e.key==='Enter'){e.preventDefault();kirimPesan($('iMsg').value);$('iMsg').blur()}});
document.querySelectorAll('#msgCh span').forEach(b=>b.onclick=()=>{$('iMsg').value=b.dataset.m;kirimPesan(b.dataset.m)});
