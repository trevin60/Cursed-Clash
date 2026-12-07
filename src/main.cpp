#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <string>

struct Fighter {
    Vector3 pos;
    float health = 100.0f;
    float attackClock = 0.0f;
    float hitFlash = 0.0f;
    int combo = 0;
    const char* name;
    Color color;
};

static float ClampF(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void DrawFighter(const Fighter& f, float t, bool attacking, float side) {
    Vector3 p = f.pos;
    float bob = sinf(t * 5.0f + side) * 0.06f;
    float lunge = attacking ? 0.42f : 0.0f;
    p.x += side * lunge;
    Color c = f.hitFlash > 0 ? WHITE : f.color;
    DrawCylinderEx({p.x,p.y+0.15f,p.z},{p.x,p.y+1.0f+bob,p.z},0.28f,0.20f,8,c);
    DrawSphere({p.x,p.y+1.22f+bob,p.z},0.22f,c);
    DrawSphere({p.x,p.y+0.65f+bob,p.z+0.24f},0.13f,Fade(c,0.55f));
    DrawCylinderEx({p.x-0.22f,p.y+0.85f+bob,p.z},{p.x-0.36f,p.y+0.42f+bob,p.z+0.12f},0.09f,0.07f,6,c);
    DrawCylinderEx({p.x+0.22f,p.y+0.85f+bob,p.z},{p.x+0.36f,p.y+0.42f+bob,p.z+0.12f},0.09f,0.07f,6,c);
    DrawCylinderEx({p.x-0.12f,p.y+0.22f,p.z},{p.x-0.17f,p.y-0.10f,p.z+0.05f},0.11f,0.08f,6,DARKGRAY);
    DrawCylinderEx({p.x+0.12f,p.y+0.22f,p.z},{p.x+0.17f,p.y-0.10f,p.z+0.05f},0.11f,0.08f,6,DARKGRAY);
    if (attacking) {
        Vector3 fx = {p.x + side*0.55f, p.y+0.82f, p.z+0.18f};
        DrawSphere(fx, 0.24f, Fade(YELLOW,0.7f));
        DrawSphere(fx, 0.12f, WHITE);
    }
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Cursed Clash - Spectator Arena");
    SetTargetFPS(60);
    InitAudioDevice();

    Wave wave = GenWaveSine(440.0f, 0.18f, 0.25f);
    Sound hitSound = LoadSoundFromWave(wave);
    UnloadWave(wave);

    Fighter a{{-2.0f,0,0},100,0,0,0,"AZURE",SKYBLUE};
    Fighter b{{ 2.0f,0,0},100,0,0,0,"WRAITH",PURPLE};
    Camera3D camera = {{0,4.0f,9.0f},{0,0.8f,0},{0,1,0},45.0f,CAMERA_PERSPECTIVE};
    float yaw = 0.0f, pitch = 0.18f, distance = 9.0f;
    bool paused = false, finished = false;
    float matchTime = 90.0f, elapsed = 0.0f, shake = 0.0f;
    std::string lastMove = "MATCH START";
    float moveLabelTime = 2.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_P)) paused = !paused;
        if (IsKeyPressed(KEY_R)) {
            a.health=b.health=100; a.combo=b.combo=0; a.attackClock=b.attackClock=0;
            matchTime=90; elapsed=0; finished=false; lastMove="MATCH START"; moveLabelTime=2;
        }
        if (IsKeyPressed(KEY_HOME)) { yaw=0; pitch=0.18f; distance=9; }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            Vector2 d = GetMouseDelta();
            yaw -= d.x * 0.006f;
            pitch = ClampF(pitch + d.y * 0.004f, -0.15f, 1.0f);
        }
        distance = ClampF(distance - GetMouseWheelMove()*0.8f, 4.0f, 18.0f);

        if (!paused && !finished) {
            elapsed += dt; matchTime -= dt;
            a.attackClock += dt; b.attackClock += dt;
            a.hitFlash = fmaxf(0,a.hitFlash-dt); b.hitFlash = fmaxf(0,b.hitFlash-dt);
            moveLabelTime = fmaxf(0,moveLabelTime-dt);
            if (a.attackClock > 1.65f) {
                a.attackClock=0;
                int move = GetRandomValue(0,3);
                const char* names[]={"Divergent Fist","Black Flash","Cursed Technique: Reversal","Domain Expansion"};
                lastMove=std::string("AZURE: ")+names[move]; moveLabelTime=1.4f;
                float damage[] = {7,13,10,18};
                b.health=ClampF(b.health-damage[move],0,100); b.hitFlash=0.18f;
                a.combo++; shake=0.12f; PlaySound(hitSound);
            }
            if (b.attackClock > 1.9f) {
                b.attackClock=0;
                int move = GetRandomValue(0,3);
                const char* names[]={"Divergent Fist","Black Flash","Cursed Technique: Reversal","Domain Expansion"};
                lastMove=std::string("WRAITH: ")+names[move]; moveLabelTime=1.4f;
                float damage[] = {6,12,9,17};
                a.health=ClampF(a.health-damage[move],0,100); a.hitFlash=0.18f;
                b.combo++; shake=0.12f; PlaySound(hitSound);
            }
            if (a.health<=0 || b.health<=0 || matchTime<=0) finished=true;
        }
        shake=fmaxf(0,shake-dt);
        Vector3 target={0,0.8f,0};
        camera.position={sinf(yaw)*cosf(pitch)*distance, 2.0f+sinf(pitch)*distance, cosf(yaw)*cosf(pitch)*distance};
        if (shake>0) { camera.position.x += GetRandomValue(-10,10)*shake; camera.position.y += GetRandomValue(-10,10)*shake; }
        camera.target=target;

        BeginDrawing();
        ClearBackground({8,8,18,255});
        BeginMode3D(camera);
            DrawPlane({0,-0.12f,0},{24,24},{18,18,34,255});
            for(int i=-5;i<=5;i++) {
                DrawLine3D({(float)i,0,-5},{(float)i,0,5},Fade(DARKBLUE,0.45f));
                DrawLine3D({-5,0,(float)i},{5,0,(float)i},Fade(DARKBLUE,0.45f));
            }
            DrawCircle3D({0,0.01f,0},3.2f,{0,1,0},90,Fade(SKYBLUE,0.18f));
            DrawFighter(a,elapsed,a.attackClock>1.25f,1);
            DrawFighter(b,elapsed,b.attackClock>1.5f,-1);
        EndMode3D();

        DrawText("CURSED CLASH", 24, 18, 30, RAYWHITE);
        DrawText(a.name, 28, 65, 20, SKYBLUE);
        DrawRectangle(28,92,360,18,DARKGRAY); DrawRectangle(28,92,(int)(360*a.health/100),18,SKYBLUE);
        DrawText(b.name, GetScreenWidth()-388,65,20,PURPLE);
        DrawRectangle(GetScreenWidth()-388,92,360,18,DARKGRAY);
        DrawRectangle(GetScreenWidth()-388+(int)(360*(1-b.health/100)),92,(int)(360*b.health/100),18,PURPLE);
        DrawText(TextFormat("TIME  %02d", (int)fmaxf(0,matchTime)), GetScreenWidth()/2-48,24,24,YELLOW);
        DrawText(TextFormat("COMBOS  %d  :  %d",a.combo,b.combo),GetScreenWidth()/2-100,58,18,LIGHTGRAY);
        if(moveLabelTime>0) DrawText(lastMove.c_str(),GetScreenWidth()/2-MeasureText(lastMove.c_str(),22)/2,GetScreenHeight()-92,22,YELLOW);
        if(paused) { DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,0.45f)); DrawText("PAUSED",GetScreenWidth()/2-75,GetScreenHeight()/2-20,40,WHITE); }
        if(finished) {
            const char* winner = a.health==b.health ? "DRAW" : (a.health>b.health ? "AZURE WINS" : "WRAITH WINS");
            DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,0.65f));
            DrawText(winner,GetScreenWidth()/2-MeasureText(winner,42)/2,GetScreenHeight()/2-45,42,YELLOW);
            DrawText("Press R to restart",GetScreenWidth()/2-105,GetScreenHeight()/2+12,20,WHITE);
        }
        DrawText("P: pause   R: restart   Right-drag: orbit   Wheel: zoom   HOME: reset camera",24,GetScreenHeight()-28,16,LIGHTGRAY);
        EndDrawing();
    }
    UnloadSound(hitSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}