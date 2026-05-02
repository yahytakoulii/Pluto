#include "header.h"

Animation *getCurrentAnimation(Joueur *J)
{
    if (J->state == STATE_JUMP) return &J->jump;
    if (J->state == STATE_FIRE) return &J->fire;
    if (J->state == STATE_DIE)  return &J->die;
    return &J->walk;
}

void setPlayerState(Joueur *J, PlayerState state)
{
    if (J->state != state)
    {
        J->state = state;
        J->currentFrame = 0;
        J->lastFrameTime = 0;
    }
    if (state == STATE_WALK) J->frameDelay = 110;
    else if (state == STATE_JUMP) J->frameDelay = 90;
    else if (state == STATE_FIRE) J->frameDelay = 70;
    else if (state == STATE_DIE)  J->frameDelay = 120;
}

int initialiserJoueur(Joueur *J, SDL_Renderer *renderer, int x, int y)
{
    SDL_Surface *surf;
    int texW, texH;

    memset(J, 0, sizeof(Joueur));

    char *paths[] = {"assets/walk.png", "assets/jump.png", "assets/fire.png", "assets/die.png"};
    Animation *anims[] = {&J->walk, &J->jump, &J->fire, &J->die};
    int r[] = {WALK_ROWS, JUMP_ROWS, FIRE_ROWS, DIE_ROWS};
    int c[] = {WALK_COLS, JUMP_COLS, FIRE_COLS, DIE_COLS};

    for(int i=0; i<4; i++) {
        surf = IMG_Load(paths[i]);
        if(!surf) return 0;
        anims[i]->texture = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_QueryTexture(anims[i]->texture, NULL, NULL, &texW, &texH);
        anims[i]->rows = r[i];
        anims[i]->cols = c[i];
        anims[i]->frameW = texW / c[i];
        anims[i]->frameH = texH / r[i];
        SDL_FreeSurface(surf);
    }

    J->posScreen = (SDL_Rect){x, y, PLAYER_W, PLAYER_H};
    J->startX = x; J->startY = y;
    J->posYFloat = (float)y;
    J->state = STATE_WALK;
    J->facing = FACE_RIGHT;
    J->frameDelay = 100;
    J->maxVies = 5;
    J->vies = J->maxVies;
    J->speed = PLAYER_SPEED;
    J->alive = 1;
    J->visible = 1;

    return 1;
}

void libererJoueur(Joueur *J)
{
    SDL_DestroyTexture(J->walk.texture);
    SDL_DestroyTexture(J->jump.texture);
    SDL_DestroyTexture(J->fire.texture);
    SDL_DestroyTexture(J->die.texture);
}

void updateJoueur(Joueur *J, const Uint8 *keys, SDL_Scancode left, SDL_Scancode right, SDL_Scancode jumpKey, Uint32 now)
{
    Animation *anim;

    if (J->alive && J->visible)
    {
        J->moveLeft = (keys[left] && !keys[right]);
        J->moveRight = (keys[right] && !keys[left]);
        if (J->moveLeft) J->facing = FACE_LEFT;
        else if (J->moveRight) J->facing = FACE_RIGHT;

        if (keys[jumpKey] && !J->isJumping)
        {
            J->isJumping = 1;
            J->velY = -14.0f;
            setPlayerState(J, STATE_JUMP);
        }
    }

    if (!J->alive) setPlayerState(J, STATE_DIE);

    if (J->alive)
    {
        if (J->moveLeft) J->posScreen.x -= J->speed;
        if (J->moveRight) J->posScreen.x += J->speed;

        if (J->posScreen.x < 0) J->posScreen.x = 0;
        if (J->posScreen.x + J->posScreen.w > SCREEN_W) J->posScreen.x = SCREEN_W - J->posScreen.w;

        if (J->isJumping)
        {
            J->velY += 0.7f;
            J->posYFloat += J->velY;
            J->posScreen.y = (int)J->posYFloat;
            if (J->posScreen.y >= GROUND_Y)
            {
                J->posScreen.y = GROUND_Y;
                J->posYFloat = (float)GROUND_Y;
                J->velY = 0.0f;
                J->isJumping = 0;
                if (J->alive) setPlayerState(J, STATE_WALK);
            }
        }
        else if (J->state != STATE_FIRE) setPlayerState(J, STATE_WALK);
    }

    anim = getCurrentAnimation(J);
    if (now - J->lastFrameTime >= J->frameDelay)
    {
        J->lastFrameTime = now;
        J->currentFrame++;
        if (J->currentFrame >= anim->cols)
        {
            if (J->state == STATE_FIRE)
            {
                J->currentFrame = 0;
                setPlayerState(J, J->isJumping ? STATE_JUMP : STATE_WALK);
            }
            else if (J->state == STATE_DIE) J->currentFrame = anim->cols - 1;
            else J->currentFrame = 0;
        }
    }

    anim = getCurrentAnimation(J);
    J->posSprite = (SDL_Rect){J->currentFrame * anim->frameW, J->facing * anim->frameH, anim->frameW, anim->frameH};
}

void renderJoueur(SDL_Renderer *renderer, Joueur *J, SDL_Rect camera)
{
    if (!J->visible) return;
    Animation *anim = getCurrentAnimation(J);
    SDL_Rect dst = {J->posScreen.x - camera.x, J->posScreen.y - camera.y, J->posScreen.w, J->posScreen.h};
    SDL_RenderCopy(renderer, anim->texture, &J->posSprite, &dst);
}
