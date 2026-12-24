let DM=null;
function mulaiDemo(){
 if(demo)return;demo=true;if(ws){ws.onclose=null;try{ws.close()}catch(e){}}setLink('demo');
 const v={jB:30,jW:60,jM:400,kp:15,ks:1,ka:0,lk:20,sMin:0,sMax:180,sp:2,jd:30,of:0,bl:0,lg:8,ki:3,wh:15,bt:30,wd:10,ab:3,pa:1,cm:10,pr:90,aj:1,la:1,bz:1,al:1,lz:1,sh:1,br:1,ia:1,dh:1,
  zp:1,zpA:0,zpB:25,zpD:40,zi:0,ziA:150,ziB:180,jo:0,j1:1320,j2:330,sy:0,om:1,ob:70,ot:30,ok:1,bj:0,rs:9,rp:2,tb:1,sj:1,hr:0,pm:0};
 DM={ex:5,exP:-1,exS:0,boot:performance.now(),st:'REKAM',m:0,mn:0,man:90,a:0,dir:1,ta:90,td:-1,lk:0,n:0,lz:0,mu:0,p:0,cari:0,ign:0,t0:0,bg:new Array(181).fill(-2),door:0,doorT:0,doorAng:0,doorOpen:false,person:null,last:performance.now()};
 const h=new Date().getHours(),c=new Array(24).fill(0),s=new Array(24).fill(-999);
 for(let i=0;i<=h;i++){c[i]=[0,0,1,0,0,0,1,3,2,1,0,1,2,1,0,1,0,2,3,1,0,0,1,0][i]||0;s[i]=Math.round((27+3*Math.sin((i-8)/24*2*Math.PI))*10)}
 terima({t:'cfg',v,ir:[0x45,0x46,0x47,0x44,0x40,0x43,0x07,0x15,0x09,0x19,0x0D,0x16,0x0C,0x18,0x5E,0x08,0x1C,0x5A,0x42,0x52,0x4A],ssid:'RADAR-FAIRUZ',pass:'fairuz123',host:'radar.fairuz',ip:'192.168.4.1',ver:'2.0 DEMO',aj:-1,rst:false,jk:true});
 terima({t:'hist',jk:true,c,s});
 dLog('SYS','Mode demo: data disimulasikan, belum tersambung ke alat');dLog('SYS','Merekam peta latar...');
 setInterval(demoTick,50);
 setInterval(()=>{if(!DM.person&&Math.random()<.5)(Math.random()<.4?demoPintu:demoOrang)()},9000);setTimeout(demoOrang,6000);
}
function dLog(k,m){terima({t:'log',k,m,ago:0})}

const DW=[[-260,0,-260,360],[-260,360,140,360],[140,360,140,0],[-260,0,30,0],[120,0,140,0],[-260,260,-160,260],[-160,260,-160,360],[-260,90,-190,90],[-190,90,-190,0]];
function dHit(dx,dy,x1,y1,x2,y2){const ex=x2-x1,ey=y2-y1,den=dx*ey-dy*ex;if(Math.abs(den)<1e-9)return 1e9;const t=(x1*ey-y1*ex)/den,u=(x1*dy-y1*dx)/den;return(t>2&&u>=0&&u<=1)?t:1e9}
function dRay(a,gerak){const dx=Math.cos(a*D2R),dy=Math.sin(a*D2R);let b=1e9;for(const w of DW)b=Math.min(b,dHit(dx,dy,...w));
 const da=(gerak?DM.doorAng:0)*D2R;b=Math.min(b,dHit(dx,dy,120,0,120-85*Math.cos(da),85*Math.sin(da)));
 if(gerak&&DM.person){const p=DM.person,bb=dx*p.x+dy*p.y,c=p.x*p.x+p.y*p.y-400,d=bb*bb-c;if(d>0){const t=bb-Math.sqrt(d);if(t>0)b=Math.min(b,t)}}return b}
function dUkur(a,gerak=true){let s=0;for(let k=-6;k<=6;k+=3)s+=dRay(a+k,gerak);let d=Math.min(dRay(a,gerak),s/5+4)+(Math.random()-.5)*2;d=Math.round(d);return d>C.v.jM?-1:d}
function dBeda(a,d){const i=Math.round(a);if(C.v.zi&&i>=Math.min(C.v.ziA,C.v.ziB)&&i<=Math.max(C.v.ziA,C.v.ziB))return false;const b=DM.bg[i];if(d<0||b===-2)return false;if(b===-1)return true;return b-d>=C.v.kp}
function demoOrang(){DM.person={x:-180+Math.random()*50,y:90+Math.random()*160,vx:45+Math.random()*30,vy:(Math.random()-.5)*60,life:10};if(C.v.pa)setTimeout(()=>{if(DM.person)dLog('PIR','Gerakan terdeteksi')},500)}
function demoPintu(){DM.door=80;DM.doorT=performance.now()+3500;setTimeout(()=>{if(!DM.person)demoOrang()},900)}
function demoTick(){
 const t=performance.now(),dt=Math.min(.1,(t-DM.last)/1000),v=C.v;DM.last=t;
 DM.doorAng+=((t<DM.doorT?DM.door:0)-DM.doorAng)*Math.min(1,dt*3);
 const P=DM.person;if(P){P.x+=P.vx*dt;P.y+=P.vy*dt;P.life-=dt;if(P.y>300||P.y<50)P.vy*=-1;if(P.x>100||P.x<-210)P.vx*=-1;if(P.life<=0)DM.person=null}
 DM.p=v.pa?(DM.person?1:0):3;
 const kec=v.sp/v.jd*1000*dt;let st='MENYAPU',d=-1;
 const sapu=()=>{DM.a+=DM.dir*kec;if(DM.a>=v.sMax){DM.a=v.sMax;DM.dir=-1}if(DM.a<=v.sMin){DM.a=v.sMin;DM.dir=1}};
 if(DM.st==='REKAM'){DM.a+=kec;d=dUkur(DM.a,false);DM.bg[Math.round(Math.min(180,DM.a))]=d<0?-1:d;st='MEREKAM LATAR';
  if(DM.a>=v.sMax){for(let i=1;i<180;i++)if(DM.bg[i]===-2)DM.bg[i]=DM.bg[i-1];DM.st='JALAN';DM.ref=DM.bg.slice();dLog('SYS','Peta latar siap');DM.dir=-1}}
 else if(DM.mn){DM.a+=(DM.man-DM.a)*Math.min(1,dt*8);d=dUkur(DM.a);st='MANUAL';DM.lk=0}
 else if(DM.lk){const p=DM.person;if(p){const pa=Math.atan2(p.y,p.x)*R2D;DM.ta+=Math.max(-v.ki,Math.min(v.ki,pa-DM.ta));DM.td=Math.round(Math.hypot(p.x,p.y))}
  DM.a=DM.ta+Math.sin(t/90)*v.lg*.6;d=dUkur(DM.a);st='MELACAK TARGET';
  if(!p||(v.bt&&t-DM.t0>v.bt*1000)){DM.lk=0;DM.ign=t+v.ab*1000;dLog('SCAN',(p?'Batas waktu melacak':'Target hilang')+' ('+Math.round((t-DM.t0)/1000)+' dtk)')}}
 else if(DM.m===2&&v.pa&&!DM.person&&t>DM.cari){DM.a+=(v.pr-DM.a)*Math.min(1,dt*4);d=dUkur(DM.a);st='MENJAGA'}
 else{if(DM.m===2&&DM.person)DM.cari=t+v.cm*1000;sapu();d=dUkur(DM.a);st=DM.m===0?'MENYAPU':DM.m===1?'MEMINDAI GERAKAN':'MENCARI TARGET';
  const di=Math.round(DM.a),zp=v.zp&&di>=Math.min(v.zpA,v.zpB)&&di<=Math.max(v.zpA,v.zpB);
  if(DM.m>0&&t>DM.ign&&!zp&&dBeda(DM.a,d)&&DM.person){DM.lk=1;DM.ta=DM.a;DM.td=d;DM.t0=t;DM.n++;dLog('LOCK','Target '+d+'cm · '+Math.round(DM.a)+'°');HIST.c[new Date().getHours()]++;terima({t:'hist',jk:true,c:HIST.c,s:HIST.s})}}

 if(DM.ref){const i=Math.round(DM.a);if(v.zp&&i>=Math.min(v.zpA,v.zpB)&&i<=Math.max(v.zpA,v.zpB)&&d>0){const r=DM.ref[i];
  if(r>0&&r-d>=v.zpD){if(!DM.doorOpen){DM.doorOpen=true;DM.doorT2=performance.now();dLog('DOOR','Pintu dibuka · '+d+'cm · '+i+'°');HIST.c[new Date().getHours()]++;terima({t:'hist',jk:true,c:HIST.c,s:HIST.s})}}
  else if(DM.doorOpen&&DM.doorAng<5){DM.doorOpen=false;dLog('DOOR','Pintu tertutup')}}}
 const lz=DM.lz||v.lz===2||(v.lz===1&&DM.lk)?1:0;
 const prevA=S.a;
 terima({t:'s',a:Math.round(DM.a),d,ta:Math.round(DM.ta),td:DM.td,m:DM.m,mn:DM.mn,st,lk:DM.lk,n:DM.n,du:DM.lk?Math.floor((t-DM.t0)/1000):0,p:DM.p,tc:285,hm:62,mu:DM.mu,lz,bg:DM.st!=='REKAM'?1:0,dr:DM.doorOpen?1:0,jd:0,ik:DM.ik?1:0,lg:(DM.lg>=0&&t<DM.lgS)?DM.lg:-1,fx:t<(DM.fxS||0)?DM.fx:(DM.ik?5:(DM.lg>=0&&t<DM.lgS?6:0)),rk:st==='MEREKAM LATAR'?Math.min(99,Math.round((DM.a-0)/180*100)):-1,...dEks(t,st),...((t<(DM.fxS||0)||DM.ik||(DM.lg>=0&&t<DM.lgS))?{eg:5}:{}),_dir:Math.sign(Math.round(DM.a)-prevA)||S._dir||1});
}
function dEks(t,st){let e=0,g=0;
 if(t<DM.exS){e=DM.exP;if(e===7){e=6;g=2}else if(e===8){e=6;g=1}}
 else if(t-DM.boot<2500)e=5;
 else if(DM.lk){if(DM.m===0){e=6;g=2}else if(DM.m===2){e=6;g=t-DM.t0<900?1:0}else e=1}
 else if(DM.doorOpen&&t-(DM.doorT2||0)<3000)e=3;
 else if(st==='MENJAGA'){if(!DM.diam)DM.diam=t;e=t-DM.diam>C.v.ot*1000?4:0}
 else if(st==='MENCARI TARGET'||st==='MEMINDAI GERAKAN')e=DM.person?2:0;
 if(st!=='MENJAGA')DM.diam=0;
 return{ex:e,eg:g}}
function demoCmd(p){const i=p.indexOf(':'),c=i<0?p:p.slice(0,i),a=i<0?'':p.slice(i+1);
 if(c==='sapa'){DM.exP=5;DM.exS=performance.now()+2500}
 else if(c==='eks'){DM.exP=+a;DM.exS=performance.now()+5000}
 else if(c==='retas'){DM.fx=4;DM.fxS=performance.now()+6000}
 else if(c==='lagu'){DM.lg=+a;DM.lgS=performance.now()+12000}
 else if(c==='ikut'){DM.ik=+a}
 else if(c==='lagukirim'){DM.lg=100;DM.lgS=performance.now()+8000}
 else if(c==='msg'){terima({t:'msg',m:a});dLog('SYS','Pesan: '+a.slice(0,34))}
 else if(c==='mode'){DM.m=+a;DM.mn=0;DM.lk=0;dLog('SYS','Mode '+MODES[DM.m])}
 else if(c==='man'){DM.mn=1;DM.man=+a}
 else if(c==='laser')DM.lz=DM.lz?0:1;
 else if(c==='mute')DM.mu=DM.mu?0:1;
 else if(c==='mark')dLog('MARK','Ditandai '+(S.lk?S.td:S.d>0?S.d:'--')+'cm · '+(S.lk?S.ta:S.a)+'°');
 else if(c==='set'){const[k,x]=a.split(':');C.v[k]=+x;terima(Object.assign({},C,{v:C.v}))}
 else if(c==='relearn'){DM.st='REKAM';DM.a=C.v.sMin;DM.mn=0;DM.lk=0;DM.bg.fill(-2);dLog('SYS','Merekam peta latar...')}
 else if(c==='peta')terima({t:'map',bg:DM.bg});
 else if(c==='hist')terima({t:'hist',jk:true,c:HIST.c,s:HIST.s});
 else if(c==='learn'){C.aj=+a;terima(C);if(+a>=0)setTimeout(()=>{terima({t:'ir',c:0x52});C.aj=-1;terima(C)},1500)}
 else if(c==='reset'){dLog('SYS','Pengaturan kembali ke awal')}
 else if(c==='save')dLog('SYS','Pengaturan disimpan');
 else if(c==='restart')dLog('SYS','Restart (demo: tidak ada efek)');
}
