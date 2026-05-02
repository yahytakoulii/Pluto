#ifndef HEADER_H
#define HEADER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SCREEN_W     1280
#define SCREEN_H     720
#define WORLD_W      (SCREEN_W * 2)
#define GROUND_Y     560
#define PLAYER_W     120
#define PLAYER_H     120
#define PLAYER_SPEED 5

#define WALK_ROWS 2
#define WALK_COLS 5
#define FIRE_ROWS 2
#define FIRE_COLS 5
#define JUMP_ROWS 2
#define JUMP_COLS 7
#define DIE_ROWS  2
#define DIE_COLS  6

#define FACE_RIGHT 0
#define FACE_LEFT  1

#define MAX_BULLETS   50
#define BULLET_W      24
#define BULLET_H      8
#define BULLET_SPEED  14
#define FIRE_COOLDOWN 250

#define STATE_WALK 0
#define STATE_JUMP 1
#define STATE_FIRE 2
#define STATE_DIE  3
typedef int PlayerState;

typedef struct
{
    SDL_Texture *texture;
    int rows;
    int cols;
    int frameW;
    int frameH;
} Animation;

typedef struct
{
    int active;
    SDL_Rect rect;
    int direction;
    int owner;
} Bullet;

typedef struct
{
    Animation walk;
    Animation jump;
    Animation fire;
    Animation die;
    SDL_Rect posScreen;
    SDL_Rect posSprite;
    PlayerState state;
    int facing;
    int currentFrame;
    Uint32 lastFrameTime;
    Uint32 frameDelay;
    int score;
    int vies;
    int alive;
    int visible;
    int startX;
    int startY;
    int isJumping;
    float velY;
    float posYFloat;
    int moveLeft;
    int moveRight;
    Uint32 lastShotTime;
} Joueur;

int initialiserJoueur(Joueur *J, SDL_Renderer *renderer, int x, int y);
void libererJoueur(Joueur *J);
void updateJoueur(Joueur *J, const Uint8 *keys, SDL_Scancode left, SDL_Scancode right, SDL_Scancode jumpKey, Uint32 now);
void renderJoueur(SDL_Renderer *renderer, Joueur *J, SDL_Rect camera);
void tirerBullet(Bullet bullets[], int size, Joueur *shooter, int owner, Uint32 now);
void gererBullets(SDL_Renderer *renderer, Bullet bullets[], int size, Joueur *J1, Joueur *J2, SDL_Rect camera, int doUpdate);

#endif
