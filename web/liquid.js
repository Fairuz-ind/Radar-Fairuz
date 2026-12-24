class Liquid{
 constructor(el,onPick){this.el=el;this.items=[...el.querySelectorAll('.it')];this.onPick=onPick;this.i=0;
  this.lens=document.createElement('div');this.lens.className='lens';this.cl=document.createElement('div');this.cl.className='cl';
  this.cl.innerHTML=this.items.map(b=>b.outerHTML).join('');this.cl.querySelectorAll('.it').forEach(b=>{b.removeAttribute('id');b.setAttribute('tabindex','-1')});
  this.lens.setAttribute('aria-hidden','true');this.lens.appendChild(this.cl);el.appendChild(this.lens);
  this.x=this.w=this.v=this.vw=this.hue=this.lastDrop=this.t=0;this.drag=0;
  this.items.forEach((b,k)=>b.addEventListener('click',e=>{if(this.seret){this.seret=0;return}if(k!==this.i){this.go(k);onPick&&onPick(k,b)}}));
  el.addEventListener('pointerdown',e=>{this.drag=1;this.dx=e.clientX});
  el.addEventListener('pointermove',e=>{if(!this.drag)return;if(this.drag<2&&Math.abs(e.clientX-this.dx)<8)return;
   if(this.drag<2){this.drag=2;el.setPointerCapture(e.pointerId)}const r=el.getBoundingClientRect(),px=e.clientX-r.left;
   this.hov=this.dekat(px);this.tx=Math.max(6,Math.min(this.W-this.tw-6,px-this.tw/2));this.kick()});
  const lepas=()=>{if(this.drag===2){this.seret=1;const k=this.hov;if(k!==this.i){this.go(k);onPick&&onPick(k,this.items[k])}else{this.measure();this.kick()}setTimeout(()=>this.seret=0,50)}this.drag=0};
  el.addEventListener('pointerup',lepas);el.addEventListener('pointercancel',lepas);
  this.snap();new ResizeObserver(()=>this.run?this.measure():this.snap()).observe(el);this.kick()}
 snap(){this.measure();this.x=this.tx;this.w=this.tw;this.render(0)}
 dekat(px){let b=0,m=1e9;this.items.forEach((it,k)=>{const r=it.getBoundingClientRect(),c=r.left+r.width/2-this.el.getBoundingClientRect().left;if(Math.abs(c-px)<m){m=Math.abs(c-px);b=k}});return b}
 kick(){if(this.run)return;this.run=true;this.t=0;const loop=t=>{if(this.step(t))requestAnimationFrame(loop);else this.run=false};requestAnimationFrame(loop)}
 measure(){const r=this.el.getBoundingClientRect(),b=this.items[this.i].getBoundingClientRect();if(this.drag<2)this.tx=b.left-r.left;this.tw=b.width;this.W=r.width;this.cl.style.width=r.width+'px'}
 go(k){this.i=k;this.items.forEach((b,j)=>b.classList.toggle('on',j===k));this.cl.querySelectorAll('.it').forEach((b,j)=>b.classList.toggle('on',j===k));
  this.drag=0;this.measure();const it=this.items[k],c=this.cl.querySelectorAll('.it')[k];[it,c].forEach(e=>{e.classList.remove('play');void e.offsetWidth;e.classList.add('play')});this.kick()}
 step(t){const dt=this.t?Math.min(.05,(t-this.t)/1000):.016;this.t=t;
  if(RM){this.x=this.tx;this.w=this.tw;this.v=this.vw=0}
  else for(let n=Math.ceil(dt/.004),h=dt/n;n--;){this.v+=(170*(this.tx-this.x)-21*this.v)*h;this.x+=this.v*h;this.vw+=(170*(this.tw-this.w)-21*this.vw)*h;this.w+=this.vw*h}
  this.hue=(this.hue+Math.abs(this.v)*dt*.9)%360;this.render(this.v/60);
  return this.drag===2||Math.abs(this.v)>3||Math.abs(this.vw)>3||Math.abs(this.tx-this.x)>.3||Math.abs(this.tw-this.w)>.3}
 render(v){const sp=Math.min(1,Math.abs(v)/14),st=sp*46,dir=Math.sign(v)||1;
  const w=this.w+st,ox=this.x-(dir>0?st*.35:st*.65);
  const hh=this.el.clientHeight-12,r0=hh/2,ra=r0*(1+.35*sp),rb=r0*(1-.35*sp),fr=dir>0?ra:rb,bk=dir>0?rb:ra,sq=1-sp*0.18,L=this.lens;
  L.style.width=w+'px';L.style.transform=`translateX(${ox}px) scaleY(${sq})`;
  L.style.borderRadius=`${bk}px ${fr}px ${fr}px ${bk}px / ${r0}px ${r0}px ${r0}px ${r0}px`;L.style.setProperty('--hr',this.hue+'deg');
  this.cl.style.transformOrigin='0 50%';this.cl.style.transform=`translateX(${w/2}px) scale(${1.07+sp*.05},1.02) translateX(${-(ox+w/2)}px)`;
  if(sp>.45&&!RM){const t=performance.now();if(t-this.lastDrop>70){this.lastDrop=t;this.drop(dir>0?ox:ox+w,dir)}}}
 drop(x,dir){const d=document.createElement('i');d.className='drop';const r=4+Math.random()*6,y=this.el.clientHeight*(.2+Math.random()*.6);
  d.style.cssText=`width:${r*2}px;height:${r*2}px;left:${x-r}px;top:${y-r}px`;this.el.appendChild(d);
  d.animate([{transform:'translate(0,0) scale(1)',opacity:1},{transform:`translate(${-dir*(10+Math.random()*24)}px,${(Math.random()-.5)*34}px) scale(.2)`,opacity:0}],{duration:520+Math.random()*260,easing:'cubic-bezier(.2,.8,.3,1)'}).onfinish=()=>d.remove()}
}
document.addEventListener('pointerdown',e=>{const g=e.target.closest('.gl');if(!g||RM||g.classList.contains('lq'))return;const r=g.getBoundingClientRect(),q=document.createElement('span');q.className='rip';
 q.style.left=(e.clientX-r.left)+'px';q.style.top=(e.clientY-r.top)+'px';g.appendChild(q);setTimeout(()=>q.remove(),800);g.classList.add('press')});
['pointerup','pointercancel','pointerleave'].forEach(n=>document.addEventListener(n,()=>document.querySelectorAll('.gl.press').forEach(g=>g.classList.remove('press'))));
let kilauG=null;document.addEventListener('pointermove',e=>{if(RM)return;const g=e.target.closest('.gl');if(kilauG&&kilauG!==g)kilauG.classList.remove('kilau');kilauG=g;if(!g)return;
 const r=g.getBoundingClientRect();g.style.setProperty('--mx',(e.clientX-r.left)+'px');g.style.setProperty('--my',(e.clientY-r.top)+'px');g.classList.add('kilau')},{passive:true});
document.addEventListener('pointerup',()=>{kilauG&&kilauG.classList.remove('kilau');kilauG=null});
