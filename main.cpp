// ============================================================
//  T-REX JUNGLE CHASE — OpenGL + GLUT
//  Computer Graphics Project
//  Paste in VS Code, compile with:
//  g++ trex.cpp -o trex -lGL -lGLU -lglut -lm   (Linux)
//  g++ trex.cpp -o trex -framework OpenGL -framework GLUT (Mac)
//  Windows: link against freeglut
// ============================================================

#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// ── Window & timing ──────────────────────────────────────
int   WIN_W = 1280, WIN_H = 720;
float frame  = 0.0f;
int   paused = 0;
int   camMode = 0;   // 0=side 1=rear 2=front 3=aerial

// ── Mud particle system ───────────────────────────────────
#define MAX_MUD 300
struct MudDrop {
    float x, y, vx, vy, life, r;
    float cr, cg, cb;
    int   active;
} mud[MAX_MUD];

void spawnMud(float x, float y, float force) {
    for(int i = 0; i < MAX_MUD; i++) {
        if(!mud[i].active) {
            mud[i].x  = x; mud[i].y = y;
            mud[i].vx = ((rand()%200-100)/50.0f)*force;
            mud[i].vy = -((rand()%100+50)/40.0f)*force;
            mud[i].life = 1.0f;
            mud[i].r  = 2.0f + (rand()%5);
            mud[i].cr = 0.22f + (rand()%10)*0.01f;
            mud[i].cg = 0.14f + (rand()%8)*0.01f;
            mud[i].cb = 0.05f;
            mud[i].active = 1;
            break;
        }
    }
}

void updateMud() {
    for(int i = 0; i < MAX_MUD; i++) {
        if(!mud[i].active) continue;
        mud[i].x  += mud[i].vx;
        mud[i].y  += mud[i].vy;
        mud[i].vy += 0.15f;
        mud[i].vx *= 0.96f;
        mud[i].life -= 0.025f;
        if(mud[i].life <= 0) mud[i].active = 0;
    }
}

void drawMud() {
    for(int i = 0; i < MAX_MUD; i++) {
        if(!mud[i].active) continue;
        glColor4f(mud[i].cr, mud[i].cg, mud[i].cb, mud[i].life);
        glPushMatrix();
        glTranslatef(mud[i].x, mud[i].y, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0,0);
        for(int a=0;a<=20;a++){
            float ang = a*2*M_PI/20;
            glVertex2f(cos(ang)*mud[i].r, sin(ang)*mud[i].r*0.5f);
        }
        glEnd();
        glPopMatrix();
    }
}

// ── Math helpers ──────────────────────────────────────────
float lerp(float a, float b, float t){ return a+(b-a)*t; }
float clampf(float v,float a,float b){ return v<a?a:(v>b?b:v); }

// ── Draw circle filled ────────────────────────────────────
void fillCircle(float x, float y, float r, int segs=32) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x,y);
    for(int i=0;i<=segs;i++){
        float a=i*2*M_PI/segs;
        glVertex2f(x+cos(a)*r, y+sin(a)*r);
    }
    glEnd();
}

void fillEllipse(float x,float y,float rx,float ry,int segs=32){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x,y);
    for(int i=0;i<=segs;i++){
        float a=i*2*M_PI/segs;
        glVertex2f(x+cos(a)*rx, y+sin(a)*ry);
    }
    glEnd();
}

// ── Draw thick line ───────────────────────────────────────
void thickLine(float x1,float y1,float x2,float y2,float w){
    float dx=x2-x1, dy=y2-y1;
    float len=sqrt(dx*dx+dy*dy); if(len<0.001f) return;
    float nx=-dy/len*w*0.5f, ny=dx/len*w*0.5f;
    glBegin(GL_QUADS);
    glVertex2f(x1+nx,y1+ny); glVertex2f(x1-nx,y1-ny);
    glVertex2f(x2-nx,y2-ny); glVertex2f(x2+nx,y2+ny);
    glEnd();
}

// ── Draw tree ─────────────────────────────────────────────
void drawTree(float x, float y, float h, float w,
              float sway, float t, int dark, float alpha) {
    float sw = sin(t*0.018f+sway)*4.0f;
    glPushMatrix();

    // trunk
    float ta = dark ? 0.06f : 0.10f;
    glColor4f(ta,ta*1.3f,ta*0.5f,alpha);
    glBegin(GL_QUADS);
    glVertex2f(x-w*0.07f, y);
    glVertex2f(x-w*0.04f+sw*0.1f, y-h*0.42f);
    glVertex2f(x+w*0.04f+sw*0.1f, y-h*0.42f);
    glVertex2f(x+w*0.07f, y);
    glEnd();

    // 4 canopy layers
    float cols[4][3] = {
        {0.04f,0.10f,0.02f},{0.05f,0.12f,0.03f},
        {0.07f,0.16f,0.04f},{0.09f,0.20f,0.05f}
    };
    if(!dark){ for(int c=0;c<4;c++){cols[c][0]+=0.04f;cols[c][1]+=0.08f;cols[c][2]+=0.02f;} }

    for(int l=0;l<4;l++){
        float ly = y-h*(0.25f+l*0.18f);
        float lw = w*(0.95f-l*0.18f);
        float lh = h*(0.28f-l*0.03f);
        float so = sw*(l+1)*0.6f;
        glColor4f(cols[l][0],cols[l][1],cols[l][2],alpha);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x+so, ly);
        for(int a=0;a<=24;a++){
            float ang = a*2*M_PI/24;
            float ex = x+so+cos(ang)*lw;
            float ey = ly+sin(ang)*lh;
            glVertex2f(ex,ey);
        }
        glEnd();
    }
    glPopMatrix();
}

// ── Draw ground ───────────────────────────────────────────
void drawGround(float sx, float t) {
    float gY = WIN_H*0.57f;
    // base mud gradient (simulate with quads)
    glBegin(GL_QUADS);
    glColor4f(0.13f,0.08f,0.03f,1); glVertex2f(0,gY);
    glColor4f(0.13f,0.08f,0.03f,1); glVertex2f(WIN_W,gY);
    glColor4f(0.04f,0.02f,0.01f,1); glVertex2f(WIN_W,WIN_H);
    glColor4f(0.04f,0.02f,0.01f,1); glVertex2f(0,WIN_H);
    glEnd();

    // trail highlight
    glBegin(GL_QUADS);
    glColor4f(0,0,0,0); glVertex2f(WIN_W*0.2f,gY);
    glColor4f(0.12f,0.07f,0.02f,0.5f); glVertex2f(WIN_W*0.5f,gY);
    glColor4f(0.12f,0.07f,0.02f,0.5f); glVertex2f(WIN_W*0.5f,WIN_H);
    glColor4f(0,0,0,0); glVertex2f(WIN_W*0.2f,WIN_H);
    glEnd();

    // puddle reflections
    for(int i=0;i<6;i++){
        float px = fmod(i*148.0f-sx*0.25f, WIN_W);
        if(px<0) px+=WIN_W;
        float py = WIN_H*0.64f + i%3*14;
        glColor4f(0.15f,0.25f,0.10f,0.08f);
        fillEllipse(px,py,28+i*6,6+i,16);
    }
}

// ── Draw sky ──────────────────────────────────────────────
void drawSky(int dark) {
    glBegin(GL_QUADS);
    float d=(dark?0.5f:1.0f);
    glColor4f(0.02f*d,0.05f*d,0.01f*d,1); glVertex2f(0,0);
    glColor4f(0.02f*d,0.05f*d,0.01f*d,1); glVertex2f(WIN_W,0);
    glColor4f(0.07f*d,0.15f*d,0.04f*d,1); glVertex2f(WIN_W,WIN_H*0.62f);
    glColor4f(0.07f*d,0.15f*d,0.04f*d,1); glVertex2f(0,WIN_H*0.62f);
    glEnd();
}

// ── Draw sun shafts ───────────────────────────────────────
void drawShafts(float sx) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    for(int i=0;i<8;i++){
        float rx = fmod(i*175.0f-sx*0.06f, WIN_W+400)-200;
        float a  = 0.025f + 0.015f*((i*7)%5)/4.0f;
        glBegin(GL_QUADS);
        glColor4f(0.5f,0.9f,0.3f,0);   glVertex2f(rx-15,0);
        glColor4f(0.5f,0.9f,0.3f,a);   glVertex2f(rx+35,WIN_H*0.3f);
        glColor4f(0.5f,0.9f,0.3f,a);   glVertex2f(rx+65,WIN_H*0.75f);
        glColor4f(0.5f,0.9f,0.3f,0);   glVertex2f(rx+15,WIN_H*0.75f);
        glEnd();
    }
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}

// ── Draw fog ──────────────────────────────────────────────
void drawFog(float sx, float t) {
    for(int i=0;i<5;i++){
        float fx = fmod(i*240.0f-sx*0.12f+sin(t*0.007f+i*1.3f)*25, WIN_W+500)-250;
        float cx2 = fx+250, cy2 = WIN_H*0.50f;
        float a = 0.06f+0.03f*(i%3);
        // radial fog patch
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.45f,0.62f,0.32f,a);
        glVertex2f(cx2,cy2);
        glColor4f(0.45f,0.62f,0.32f,0);
        for(int s=0;s<=20;s++){
            float ang=s*2*M_PI/20;
            glVertex2f(cx2+cos(ang)*280, cy2+sin(ang)*WIN_H*0.14f);
        }
        glEnd();
    }
    // ground mist strip
    glBegin(GL_QUADS);
    glColor4f(0.38f,0.55f,0.25f,0.10f); glVertex2f(0,WIN_H*0.56f);
    glColor4f(0.38f,0.55f,0.25f,0.10f); glVertex2f(WIN_W,WIN_H*0.56f);
    glColor4f(0.38f,0.55f,0.25f,0);     glVertex2f(WIN_W,WIN_H*0.68f);
    glColor4f(0.38f,0.55f,0.25f,0);     glVertex2f(0,WIN_H*0.68f);
    glEnd();
}

// ── Draw bird ─────────────────────────────────────────────
void drawBirds(float t) {
    static float bx[8]={50,200,380,520,680,820,120,450};
    static float by2[8]={40,65,30,80,55,42,70,35};
    static float spd[8]={1.3f,1.8f,2.2f,1.5f,2.0f,1.6f,1.9f,2.4f};
    static float ph[8]={0,0.8f,1.6f,2.4f,3.2f,4.0f,0.4f,2.0f};
    for(int i=0;i<8;i++){
        float x=fmod(bx[i]+t*spd[i],WIN_W+150)-75;
        float y=by2[i]+sin(t*0.03f+ph[i])*14;
        float w=sin(t*0.22f+ph[i])*7;
        glColor4f(0.12f,0.30f,0.06f,0.55f);
        glLineWidth(1.5f);
        glBegin(GL_LINE_STRIP);
        glVertex2f(x-22,y+w); glVertex2f(x-11,y-4+w); glVertex2f(x,y);
        glVertex2f(x+11,y-4+w); glVertex2f(x+22,y+w);
        glEnd();
    }
    glLineWidth(1.0f);
}

// ── Draw ferns ────────────────────────────────────────────
void drawFerns(float sx, float t) {
    static float fox[40];
    static float fy[40];
    static float fg[40];
    static int init=0;
    if(!init){
        for(int i=0;i<40;i++){fox[i]=rand()%2700;fy[i]=WIN_H*(0.58f+rand()%80/1000.0f);fg[i]=rand()%628/100.0f;}
        init=1;
    }
    for(int i=0;i<40;i++){
        float fx2=fmod(fox[i]-sx*0.95f,WIN_W*3);
        if(fx2<0)fx2+=WIN_W*3;
        fx2-=60;
        if(fx2<-80||fx2>WIN_W+80) continue;
        float sw=sin(t*0.022f+fg[i])*5.0f;
        glPushMatrix();
        glTranslatef(fx2,fy[i],0);
        for(int j=0;j<6;j++){
            float ang=(-0.5f+(j*0.2f))*M_PI;
            float len=20+j%3*8;
            glColor4f(0.07f,0.20f,0.04f,0.7f);
            glLineWidth(1.8f);
            glBegin(GL_LINE_STRIP);
            glVertex2f(0,0);
            glVertex2f(cos(ang)*len*0.5f+sw, sin(ang)*len*0.4f);
            glVertex2f(cos(ang)*len+sw*1.5f, sin(ang)*len*0.6f);
            glEnd();
        }
        glPopMatrix();
    }
    glLineWidth(1.0f);
}

// ── Draw T-Rex (full detailed) ────────────────────────────
void drawTRex(float X, float Y, float SC, float run,
              int flip, float alpha) {
    glPushMatrix();
    glTranslatef(X,Y,0);
    glScalef(SC*(flip?-1.0f:1.0f), SC, 1);

    float bob   = sin(run*2)*6;
    float ts    = sin(run)*24;
    float lf    = sin(run);
    float lb    = -sin(run);
    float lf2   = cos(run);

    // ── ground shadow ──
    glColor4f(0,0,0,0.35f*alpha);
    fillEllipse(22,112,70,10);

    // ── tail ──
    glPushMatrix();
    glRotatef(sin(run)*5.0f,0,0,1);
    glColor4f(0.18f,0.26f,0.08f,alpha);
    glBegin(GL_TRIANGLE_STRIP);
    int TN=20;
    for(int i=0;i<=TN;i++){
        float tt=(float)i/TN;
        float tx=lerp(-12.0f,-155.0f,tt);
        float ty=lerp(4+bob, 35+ts, tt);
        float tw=lerp(14.0f, 4.0f, tt);
        glColor4f(lerp(0.30f,0.16f,tt),lerp(0.44f,0.24f,tt),lerp(0.12f,0.06f,tt),alpha);
        glVertex2f(tx, ty-tw*0.5f);
        glVertex2f(tx, ty+tw*0.5f);
    }
    glEnd();
    // dorsal spines on tail
    for(int s=0;s<7;s++){
        float tx=lerp(-10.0f,-130.0f,s/6.0f);
        float ty=lerp(bob,24+ts,s/6.0f)-3;
        glColor4f(0.16f,0.25f,0.07f,alpha);
        glBegin(GL_TRIANGLES);
        glVertex2f(tx,ty); glVertex2f(tx-3,ty-7-s*0.5f); glVertex2f(tx+3,ty-7-s*0.5f);
        glEnd();
    }
    glPopMatrix();

    // ── rear leg ──
    float ky1=lf*32*0.45f, kx1=65, f1x=kx1+lb*28*0.35f, f1y=100;
    glColor4f(0.22f,0.32f,0.10f,alpha);
    thickLine(15,22+bob, kx1,kx1*0.75f+10, 18);
    thickLine(kx1,kx1*0.75f+10, f1x,f1y, 15);

    // ── body ──
    glPushMatrix();
    glRotatef(sin(run)*3.0f,0,0,1);
    // body base
    glColor4f(0.30f,0.43f,0.16f,alpha);
    fillEllipse(22,bob,55,34);
    // belly lighter
    glColor4f(0.44f,0.58f,0.22f,alpha);
    fillEllipse(24,bob+12,38,22);
    // body highlight top
    glColor4f(0.38f,0.52f,0.20f,alpha*0.6f);
    fillEllipse(20,bob-14,30,10);
    // dorsal spines
    for(int s=0;s<6;s++){
        float sx2=-8+s*13, sy=-28+bob+sin(run*1.1f+s*0.5f)*3;
        glColor4f(0.20f,0.30f,0.10f,alpha);
        glBegin(GL_TRIANGLES);
        glVertex2f(sx2,sy); glVertex2f(sx2-3,sy-8-s); glVertex2f(sx2+3,sy-8-s);
        glEnd();
    }
    glPopMatrix();

    // ── front leg ──
    float kx2=30+lf*32*0.45f, ky2=62, f2x=kx2+lf2*20*0.3f, f2y=95;
    glColor4f(0.30f,0.44f,0.16f,alpha);
    thickLine(28,22+bob, kx2,ky2, 20);
    thickLine(kx2,ky2, f2x,f2y, 16);
    // claws
    for(int c=0;c<3;c++){
        glColor4f(0.10f,0.16f,0.05f,alpha);
        thickLine(f2x+(c-1)*12,f2y, f2x+(c-1)*10,f2y+12, 3.5f);
    }
    // mud spawn on footstep
    if(fabs(sin(run))>0.88f && flip==0){
        float mx = X + (flip?-1:1)*(f2x*SC);
        float my = Y + f2y*SC;
        spawnMud(mx, my, fabs(sin(run))*0.9f);
    }

    // ── tiny arms ──
    glColor4f(0.22f,0.32f,0.10f,alpha);
    thickLine(62,-8+bob, 80,10+bob, 6.5f);
    thickLine(80,10+bob, 86,5+bob, 4.0f);

    // ── neck ──
    glColor4f(0.30f,0.42f,0.14f,alpha);
    thickLine(48,-8+bob, 88,-46+bob, 28);
    glColor4f(0.36f,0.50f,0.18f,alpha);
    thickLine(50,-8+bob, 88,-44+bob, 24);

    // ── head ──
    glPushMatrix();
    glTranslatef(92+sin(run)*4, -50+bob, 0);
    glRotatef(sin(run)*4.0f, 0,0,1);
    // skull
    glColor4f(0.36f,0.50f,0.22f,alpha);
    fillEllipse(-2,0,34,20);
    // top highlight
    glColor4f(0.42f,0.58f,0.26f,alpha*0.7f);
    fillEllipse(-5,-8,22,12);
    // upper jaw
    glColor4f(0.30f,0.42f,0.16f,alpha);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(18,-4);
    float jpts[8][2]={{18,-4},{30,-4},{42,-2},{52,0},{54,4},{50,6},{36,6},{18,4}};
    for(int p=0;p<8;p++) glVertex2f(jpts[p][0],jpts[p][1]);
    glEnd();
    // lower jaw
    float jaw=5+sin(run*0.4f)*2.5f;
    glColor4f(0.26f,0.38f,0.14f,alpha);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(36,7+jaw*0.5f);
    glVertex2f(18,4); glVertex2f(30,5+jaw*0.5f); glVertex2f(42,6+jaw*0.7f);
    glVertex2f(52,9+jaw); glVertex2f(55,12+jaw); glVertex2f(50,14+jaw);
    glVertex2f(34,13+jaw); glVertex2f(18,8);
    glEnd();
    // inner mouth / gum
    glColor4f(0.55f,0.12f,0.08f,alpha);
    fillEllipse(38,5+jaw*0.5f,13,5);
    // tongue
    glColor4f(0.75f,0.18f,0.18f,alpha);
    fillEllipse(42,7+jaw*0.7f,8,3);
    // upper teeth
    for(int k=0;k<7;k++){
        glColor4f(0.92f,0.88f,0.76f,alpha);
        float tx=20+k*5.0f;
        glBegin(GL_TRIANGLES);
        glVertex2f(tx,-2); glVertex2f(tx-1.5f,7); glVertex2f(tx+1.5f,7);
        glEnd();
    }
    // lower teeth
    for(int k=0;k<6;k++){
        glColor4f(0.86f,0.82f,0.70f,alpha);
        float tx=22+k*5.0f;
        glBegin(GL_TRIANGLES);
        glVertex2f(tx,6+jaw); glVertex2f(tx-1.5f,6+jaw-7); glVertex2f(tx+1.5f,6+jaw-7);
        glEnd();
    }
    // eye socket
    glColor4f(0.10f,0.16f,0.06f,alpha);
    fillEllipse(-8,-8,9,8);
    // iris
    glColor4f(0.85f,0.72f,0.10f,alpha);
    fillEllipse(-8,-8,7,6);
    // pupil
    glColor4f(0.03f,0.02f,0.01f,alpha);
    fillEllipse(-8,-8,2,5);
    // specular
    glColor4f(1,1,1,alpha*0.9f);
    fillCircle(-5,-10,1.8f,12);
    // nostril
    glColor4f(0.16f,0.22f,0.08f,alpha);
    fillEllipse(20,-5,2.5f,1.5f,12);
    // brow ridge
    glColor4f(0.18f,0.26f,0.09f,alpha);
    thickLine(-18,-14, 8,-12, 4);
    glPopMatrix();

    glPopMatrix();
}

// ── Draw human ────────────────────────────────────────────
void drawHuman(float X, float Y, float SC, float run,
               float sr, float sg, float sb,  // shirt color
               float kr, float kg, float kb,  // skin color
               float alpha) {
    glPushMatrix();
    glTranslatef(X,Y,0);
    glScalef(SC,SC,1);

    float la=sin(run)*32, ra=-sin(run)*32;
    float ll=sin(run)*38, rl=-sin(run)*38;
    float bob=sin(run*2)*2;

    // shadow
    glColor4f(0,0,0,0.28f*alpha);
    fillEllipse(0,8,12,3);

    // legs
    glColor4f(0.16f,0.16f,0.50f,alpha);
    thickLine(-4,-12+bob, -5+ll*0.55f,-44, 7);
    thickLine(-5+ll*0.55f,-44, -4+ll*0.38f,-68, 7);
    thickLine(4,-12+bob, 5+rl*0.55f,-44, 7);
    thickLine(5+rl*0.55f,-44, 4+rl*0.38f,-68, 7);
    // shoes
    glColor4f(0.06f,0.05f,0.02f,alpha);
    fillEllipse(-4+ll*0.38f,-69,8,4);
    fillEllipse(4+rl*0.38f,-69,8,4);

    // torso
    glColor4f(sr,sg,sb,alpha);
    glBegin(GL_QUADS);
    glVertex2f(-9,-12+bob); glVertex2f(9,-12+bob);
    glVertex2f(9,14+bob);   glVertex2f(-9,14+bob);
    glEnd();

    // arms
    glColor4f(kr,kg,kb,alpha);
    thickLine(-7,-6+bob, -13+la*0.45f,-22, 5.5f);
    thickLine(-13+la*0.45f,-22, -16+la*0.32f,-38, 5.5f);
    thickLine(7,-6+bob, 13+ra*0.45f,-22, 5.5f);
    thickLine(13+ra*0.45f,-22, 16+ra*0.32f,-38, 5.5f);

    // neck
    glColor4f(kr,kg,kb,alpha);
    thickLine(0,-12+bob, 0,-22+bob, 7);

    // head
    fillEllipse(0,-30+bob,9,10);
    // hair
    glColor4f(0.08f,0.04f,0.02f,alpha);
    fillEllipse(0,-37+bob,9,7);
    // eyes
    glColor4f(0.04f,0.03f,0.02f,alpha);
    fillCircle(-3,-30+bob,1.5f,8);
    fillCircle(3,-30+bob,1.5f,8);
    // scared open mouth
    glColor4f(0.42f,0.10f,0.06f,alpha);
    fillEllipse(0,-25+bob,3.5f,4);
    glColor4f(0.92f,0.82f,0.70f,alpha);
    fillEllipse(0,-25+bob,2,1.5f);

    glPopMatrix();
}

// ── Draw letterbox ────────────────────────────────────────
void drawLetterbox(){
    glColor4f(0,0,0,1);
    glBegin(GL_QUADS);
    glVertex2f(0,0); glVertex2f(WIN_W,0);
    glVertex2f(WIN_W,WIN_H*0.055f); glVertex2f(0,WIN_H*0.055f);
    glVertex2f(0,WIN_H*0.945f); glVertex2f(WIN_W,WIN_H*0.945f);
    glVertex2f(WIN_W,WIN_H); glVertex2f(0,WIN_H);
    glEnd();
}

// ── Static tree positions ─────────────────────────────────
static float treeX[60], treeY[60], treeH[60], treeW[60], treeG[60];
static int   treeD[60], treesInit=0;

void initTrees(){
    srand(42);
    for(int i=0;i<60;i++){
        treeX[i]=(float)(rand()%2700);
        treeY[i]=(float)(rand()%(int)(WIN_H*0.35)+(int)(WIN_H*0.22));
        treeH[i]=120.0f+(rand()%180);
        treeW[i]=60.0f+(rand()%130);
        treeG[i]=(rand()%628)/100.0f;
        treeD[i]=rand()%2;
    }
    treesInit=1;
}

// ── MAIN DISPLAY ─────────────────────────────────────────
void display(){
    if(!treesInit) initTrees();

    float sx  = frame*3.8f;
    float run = frame*0.19f;

    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    // ─── 2D ortho projection ──────────────────────────────
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,WIN_W,WIN_H,0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if(camMode==0){
        // ═══ CAM A: SIDE DOLLY ══════════════════════════════
        drawSky(0);
        drawShafts(sx);
        drawBirds(frame);
        // BG trees
        for(int i=0;i<30;i++){
            float x=fmod(treeX[i]-sx*0.18f,WIN_W*3);if(x<0)x+=WIN_W*3;x-=120;
            if(x>-150&&x<WIN_W+150) drawTree(x,treeY[i],treeH[i],treeW[i],treeG[i],frame,treeD[i],0.75f);
        }
        drawFog(sx,frame);
        for(int i=30;i<50;i++){
            float x=fmod(treeX[i]-sx*0.5f,WIN_W*3);if(x<0)x+=WIN_W*3;x-=160;
            if(x>-170&&x<WIN_W+170) drawTree(x,treeY[i],treeH[i]*1.3f,treeW[i]*1.2f,treeG[i],frame,0,0.92f);
        }
        drawFerns(sx,frame);
        drawGround(sx,frame);

        // humans
        drawHuman(195,WIN_H*0.637f,0.72f,run*1.05f, 0.76f,0.19f,0.16f, 0.78f,0.63f,0.38f,1);
        drawHuman(148,WIN_H*0.635f,0.70f,run*1.05f+1.0f, 0.16f,0.35f,0.72f, 0.75f,0.56f,0.31f,1);
        drawHuman(104,WIN_H*0.638f,0.68f,run*1.05f+2.0f, 0.22f,0.60f,0.22f, 0.70f,0.56f,0.31f,1);

        // T-Rex
        drawTRex(490,WIN_H*0.587f,0.92f,run,0,1.0f);
        drawMud();
        drawLetterbox();

    } else if(camMode==1){
        // ═══ CAM B: REAR CHASE ══════════════════════════════
        // dark bg
        glColor4f(0.02f,0.05f,0.02f,1);
        glBegin(GL_QUADS); glVertex2f(0,0);glVertex2f(WIN_W,0);glVertex2f(WIN_W,WIN_H);glVertex2f(0,WIN_H); glEnd();
        drawShafts(sx);
        // trees on sides
        for(int i=0;i<10;i++){
            float x=fmod(treeX[i]*1.2f-sx*0.6f,WIN_W*3);if(x<0)x+=WIN_W*3;x-=100;
            drawTree(x,WIN_H*0.50f,280+i*20,120+i*12,(float)i,frame,1,0.9f);
            drawTree(WIN_W-x-80,WIN_H*0.52f,260+i*15,100+i*10,(float)i*1.3f,frame,1,0.9f);
        }
        drawFog(sx,frame);
        // perspective ground path
        glBegin(GL_QUADS);
        glColor4f(0.12f,0.08f,0.03f,0.85f); glVertex2f(WIN_W*0.38f,WIN_H*0.44f);
        glColor4f(0.12f,0.08f,0.03f,0.85f); glVertex2f(WIN_W*0.62f,WIN_H*0.44f);
        glColor4f(0.06f,0.03f,0.01f,1);     glVertex2f(WIN_W,WIN_H);
        glColor4f(0.06f,0.03f,0.01f,1);     glVertex2f(0,WIN_H);
        glEnd();
        // small humans ahead
        drawHuman(WIN_W*0.37f,WIN_H*0.68f,0.40f,run*1.1f, 0.76f,0.19f,0.16f, 0.78f,0.63f,0.38f,1);
        drawHuman(WIN_W*0.48f,WIN_H*0.675f,0.43f,run*1.1f+0.8f, 0.16f,0.35f,0.72f, 0.75f,0.56f,0.31f,1);
        drawHuman(WIN_W*0.56f,WIN_H*0.66f,0.38f,run*1.1f+1.6f, 0.22f,0.60f,0.22f, 0.70f,0.56f,0.31f,1);
        // T-Rex rear huge
        drawTRex(WIN_W*0.5f,WIN_H*0.47f,1.05f,run,1,1.0f);
        drawMud();
        drawLetterbox();

    } else if(camMode==2){
        // ═══ CAM C: FRONT DRAMATIC ══════════════════════════
        drawSky(1);
        drawShafts(sx);
        for(int i=0;i<30;i++){
            float x=fmod(treeX[i]-sx*0.22f,WIN_W*3);if(x<0)x+=WIN_W*3;x-=120;
            if(x>-150&&x<WIN_W+150) drawTree(x,treeY[i],treeH[i],treeW[i],treeG[i],frame,1,0.8f);
        }
        drawFog(sx,frame);
        for(int i=30;i<50;i++){
            float x=fmod(treeX[i]-sx*0.55f,WIN_W*3);if(x<0)x+=WIN_W*3;x-=160;
            if(x>-170&&x<WIN_W+170) drawTree(x,treeY[i],treeH[i]*1.3f,treeW[i]*1.2f,treeG[i],frame,0,0.95f);
        }
        drawFerns(sx,frame);
        drawGround(sx,frame);
        drawBirds(frame);
        // humans running toward camera
        drawHuman(WIN_W*0.35f,WIN_H*0.64f,0.55f,run*1.1f, 0.76f,0.19f,0.16f, 0.78f,0.63f,0.38f,1);
        drawHuman(WIN_W*0.52f,WIN_H*0.645f,0.52f,run*1.1f+0.7f, 0.16f,0.35f,0.72f, 0.75f,0.56f,0.31f,1);
        drawHuman(WIN_W*0.44f,WIN_H*0.62f,0.48f,run*1.1f+1.4f, 0.22f,0.60f,0.22f, 0.70f,0.56f,0.31f,1);
        // T-Rex facing camera
        drawTRex(WIN_W*0.5f,WIN_H*0.40f,0.50f,-run,1,1.0f);
        // roar rings
        int rframe=(int)frame%200;
        if(rframe<25){
            float rp=rframe/25.0f;
            for(int r=0;r<3;r++){
                glColor4f(0.78f,0.94f,0.58f,(0.12f*(1-rp))/(r+1));
                glLineWidth(1.5f);
                glBegin(GL_LINE_LOOP);
                float rad=30+rp*90+r*22;
                for(int a=0;a<36;a++){
                    float ang=a*2*M_PI/36;
                    glVertex2f(WIN_W*0.5f+55+cos(ang)*rad, WIN_H*0.26f+sin(ang)*rad);
                }
                glEnd();
            }
            glLineWidth(1.0f);
        }
        drawMud();
        drawLetterbox();

    } else {
        // ═══ CAM D: AERIAL ══════════════════════════════════
        glColor4f(0.03f,0.06f,0.02f,1);
        glBegin(GL_QUADS); glVertex2f(0,0);glVertex2f(WIN_W,0);glVertex2f(WIN_W,WIN_H);glVertex2f(0,WIN_H); glEnd();
        drawShafts(sx);
        // canopy blobs
        srand(99);
        for(int i=0;i<28;i++){
            float cx2=fmod((float)(rand()%2700)-sx*0.3f,WIN_W+300)-150;
            float cy2=(float)(rand()%WIN_H);
            float cr=(float)(40+rand()%120);
            glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.08f,0.22f,0.04f,0.88f);
            glVertex2f(cx2,cy2);
            glColor4f(0.04f,0.14f,0.02f,0);
            for(int a=0;a<=20;a++){float ag=a*2*M_PI/20;glVertex2f(cx2+cos(ag)*cr,cy2+sin(ag)*cr);}
            glEnd();
        }
        drawFog(sx,frame);
        // trail from above
        float trailX=WIN_W*0.5f+sin(frame*0.005f)*80;
        glColor4f(0.18f,0.11f,0.04f,0.55f);
        fillEllipse(trailX,WIN_H*0.5f,35,WIN_H*0.45f);
        // tiny humans from above
        float hclrs[3][3]={{0.76f,0.19f,0.16f},{0.16f,0.35f,0.72f},{0.22f,0.60f,0.22f}};
        for(int h=0;h<3;h++){
            float hax=trailX-60+h*25+sin(run+h)*8;
            float hay=WIN_H*0.44f+h*8;
            glColor4f(0.78f,0.63f,0.38f,1); fillCircle(hax,hay,4);
            glColor4f(hclrs[h][0],hclrs[h][1],hclrs[h][2],1); fillEllipse(hax,hay+4,4,3);
        }
        // T-Rex from above
        float trx=trailX+90, try2=WIN_H*0.5f;
        glColor4f(0.30f,0.44f,0.16f,1); fillEllipse(trx,try2,42,23);
        glColor4f(0.42f,0.56f,0.22f,1); fillEllipse(trx+10,try2,28,16);
        glColor4f(0.26f,0.38f,0.14f,1);
        thickLine(trx-35,try2, trx-90,try2+sin(run)*22, 16);
        thickLine(trx-90,try2+sin(run)*22, trx-135,try2+sin(run)*32, 10);
        glColor4f(0.38f,0.50f,0.20f,1); fillEllipse(trx+52,try2+sin(run)*3,22,12);
        drawLetterbox();
    }

    // ── HUD text (GLUT bitmap font) ───────────────────────
    const char* camLabel[4]={"CAM A - SIDE DOLLY","CAM B - REAR CHASE","CAM C - FRONT","CAM D - AERIAL"};
    glColor4f(0.78f,0.94f,0.58f,0.8f);
    glRasterPos2f(16, WIN_H*0.935f);
    const char* lbl=camLabel[camMode];
    for(int i=0;lbl[i];i++) glutBitmapCharacter(GLUT_BITMAP_8_BY_13,lbl[i]);

    char fbuf[32];
    sprintf(fbuf,"FRAME %04d",(int)frame%9999);
    glRasterPos2f(WIN_W-120.0f, WIN_H*0.935f);
    for(int i=0;fbuf[i];i++) glutBitmapCharacter(GLUT_BITMAP_8_BY_13,fbuf[i]);

    glutSwapBuffers();
}

// ── Timer ─────────────────────────────────────────────────
void timer(int v){
    if(!paused) frame+=1.0f;
    updateMud();
    glutPostRedisplay();
    glutTimerFunc(42,timer,0); // ~24fps
}

// ── Keyboard ──────────────────────────────────────────────
void keyboard(unsigned char key, int x, int y){
    if(key==' ') paused=!paused;
    if(key=='c'||key=='C') camMode=(camMode+1)%4;
    if(key=='q'||key==27)  exit(0);
}

// ── Main ──────────────────────────────────────────────────
int main(int argc, char** argv){
    memset(mud,0,sizeof(mud));
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA|GLUT_ALPHA);
    glutInitWindowSize(WIN_W,WIN_H);
    glutCreateWindow("T-Rex Jungle Chase — OpenGL CG Project");
    glClearColor(0,0,0,1);
    glutDisplayFunc(display);
    glutTimerFunc(42,timer,0);
    glutKeyboardFunc(keyboard);
    printf("Controls:\n  SPACE = pause/play\n  C     = switch camera\n  Q/ESC = quit\n");
    glutMainLoop();
    return 0;
}