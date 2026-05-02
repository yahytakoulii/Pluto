#include "header.h"

typedef enum
{
    MENU_CHARACTER_SELECT,
    GAMEPLAY
} AppState;

typedef struct
{
    SDL_Scancode left;
    SDL_Scancode right;
    SDL_Scancode jump;
    SDL_Scancode fire;
    int mouseFire;
} ControlScheme;

void afficherHUD(SDL_Renderer *renderer, TTF_Font *font, Joueur *J, int numero)
{
    if (!font) return;
    char txt[128];
    SDL_Color jaune = {255, 220, 50, 255};
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect bg = {10, 10, 280, 50};
    SDL_RenderFillRect(renderer, &bg);
    snprintf(txt, sizeof(txt), "J%d  Vies:%d  Score:%d", numero, J->vies, J->score);
    SDL_Surface *s = TTF_RenderText_Solid(font, txt, jaune);
    SDL_Texture *t = SDL_CreateTextureFromSurface(renderer, s);
    SDL_Rect d = {20, 18, s->w, s->h};
    SDL_RenderCopy(renderer, t, NULL, &d);
    SDL_DestroyTexture(t);
    SDL_FreeSurface(s);
}

static int clampCameraX(int x, int viewW)
{
    if (x < 0) return 0;
    if (x > WORLD_W - viewW) return WORLD_W - viewW;
    return x;
}

static void renderWorld(SDL_Renderer *renderer, SDL_Rect camera, int viewW)
{
    SDL_SetRenderDrawColor(renderer, 54, 54, 62, 255);
    SDL_Rect ground = {-camera.x, GROUND_Y + PLAYER_H, WORLD_W, SCREEN_H - (GROUND_Y + PLAYER_H)};
    SDL_RenderFillRect(renderer, &ground);

    SDL_SetRenderDrawColor(renderer, 90, 90, 100, 255);
    SDL_RenderDrawLine(renderer, -camera.x, GROUND_Y + PLAYER_H, WORLD_W - camera.x, GROUND_Y + PLAYER_H);

    for (int x = 0; x <= WORLD_W; x += 160)
    {
        int screenX = x - camera.x;
        if (screenX >= -20 && screenX <= viewW + 20)
        {
            SDL_RenderDrawLine(renderer, screenX, GROUND_Y + PLAYER_H - 28, screenX, GROUND_Y + PLAYER_H);
        }
    }
}

int main(void)
{
    SDL_Window *window; SDL_Renderer *renderer; TTF_Font *font;
    Joueur J1, J2; Bullet bullets[MAX_BULLETS]; SDL_Event e;
    const Uint8 *keys;
    int running = 1, splitScreen = 1, joueurActif = 1, halfW = SCREEN_W / 2;
    int characterCount = 0;
    const CharacterDefinition *characters;
    CharacterSelection selection = {0, 0, 1, 0};
    AppState state = MENU_CHARACTER_SELECT;
    ControlScheme arrows = {SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP, SDL_SCANCODE_RCTRL, 0};
    ControlScheme wasd = {SDL_SCANCODE_A, SDL_SCANCODE_D, SDL_SCANCODE_W, SDL_SCANCODE_E, 0};
    ControlScheme p1Controls, p2Controls;

    SDL_Init(SDL_INIT_VIDEO); IMG_Init(IMG_INIT_PNG); TTF_Init();
    window = SDL_CreateWindow("Projet 1A - ESPRIT", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    font = TTF_OpenFont("assets/font.ttf", 24);

    characters = getCharacterDefinitions(&characterCount);
    if (state == MENU_CHARACTER_SELECT)
    {
        if (!runCharacterSelectMenu(renderer, font, &selection))
        {
            if (font) TTF_CloseFont(font);
            SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window);
            TTF_Quit(); IMG_Quit(); SDL_Quit();
            return 0;
        }
        state = GAMEPLAY;
    }

    initialiserJoueurAvecAssets(&J1, renderer, 100, GROUND_Y, &characters[selection.p1CharacterIndex].outfits[selection.p1OutfitIndex]);
    initialiserJoueurAvecAssets(&J2, renderer, WORLD_W - 220, GROUND_Y, &characters[selection.p2CharacterIndex].outfits[selection.p2OutfitIndex]);
    J2.facing = FACE_LEFT;
    p1Controls = wasd;
    p2Controls = arrows;
    for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = 0;

    SDL_Rect lView = {0, 0, halfW, SCREEN_H}, rView = {halfW, 0, halfW, SCREEN_H};
    SDL_Rect fullView = {0, 0, SCREEN_W, SCREEN_H};
    SDL_Rect cam1 = {0, 0, halfW, SCREEN_H}, cam2 = {0, 0, halfW, SCREEN_H};
    SDL_Rect camFull = {0, 0, SCREEN_W, SCREEN_H};

    while (running)
    {
        Uint32 now = SDL_GetTicks(); keys = SDL_GetKeyboardState(NULL);
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.scancode == SDL_SCANCODE_M) 
                {
                    splitScreen = !splitScreen;
                    if (!splitScreen) {
                        J1.visible = (joueurActif == 1);
                        J2.visible = (joueurActif == 2);
                    } else {
                        J1.visible = 1; J2.visible = 1;
                    }
                }
                if (e.key.keysym.scancode == SDL_SCANCODE_K && !splitScreen)
                {
                    joueurActif = (joueurActif == 1) ? 2 : 1;
                    J1.visible = (joueurActif == 1);
                    J2.visible = (joueurActif == 2);
                }
                if (e.key.keysym.scancode == p1Controls.fire && (splitScreen || joueurActif == 1))
                    tirerBullet(bullets, MAX_BULLETS, &J1, 1, now);
                if (e.key.keysym.scancode == p2Controls.fire && (splitScreen || joueurActif == 2))
                    tirerBullet(bullets, MAX_BULLETS, &J2, 2, now);
            }
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
            {
                if (p1Controls.mouseFire && (splitScreen || joueurActif == 1)) tirerBullet(bullets, MAX_BULLETS, &J1, 1, now);
                if (p2Controls.mouseFire && (splitScreen || joueurActif == 2)) tirerBullet(bullets, MAX_BULLETS, &J2, 2, now);
            }
        }

        if (splitScreen || joueurActif == 1) 
            updateJoueur(&J1, keys, p1Controls.left, p1Controls.right, p1Controls.jump, now);
        if (splitScreen || joueurActif == 2) 
            updateJoueur(&J2, keys, p2Controls.left, p2Controls.right, p2Controls.jump, now);

        SDL_SetRenderDrawColor(renderer, 24, 24, 28, 255); SDL_RenderClear(renderer);

        if (splitScreen)
        {
            cam1.x = J1.posScreen.x - halfW / 2;
            cam1.x = clampCameraX(cam1.x, halfW);
            cam1.y = 0;
            
            cam2.x = J2.posScreen.x - halfW / 2;
            cam2.x = clampCameraX(cam2.x, halfW);
            cam2.y = 0;

            SDL_RenderSetViewport(renderer, &lView);
            renderWorld(renderer, cam1, halfW);
            renderJoueur(renderer, &J1, cam1); renderJoueur(renderer, &J2, cam1);
            gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, cam1, 1);
            afficherHUD(renderer, font, &J1, 1);

            SDL_RenderSetViewport(renderer, &rView);
            renderWorld(renderer, cam2, halfW);
            renderJoueur(renderer, &J1, cam2); renderJoueur(renderer, &J2, cam2);
            gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, cam2, 0);
            afficherHUD(renderer, font, &J2, 2);

            SDL_RenderSetViewport(renderer, NULL);
            SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
            SDL_Rect divider = {halfW - 2, 0, 4, SCREEN_H};
            SDL_RenderFillRect(renderer, &divider);
        }
        else
        {
            SDL_RenderSetViewport(renderer, &fullView);
            camFull.x = (joueurActif == 1) ? (J1.posScreen.x - SCREEN_W / 2) : (J2.posScreen.x - SCREEN_W / 2);
            camFull.x = clampCameraX(camFull.x, SCREEN_W);
            camFull.y = 0;

            renderWorld(renderer, camFull, SCREEN_W);
            renderJoueur(renderer, &J1, camFull);
            renderJoueur(renderer, &J2, camFull);
            gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, camFull, 1);
            afficherHUD(renderer, font, (joueurActif == 1 ? &J1 : &J2), joueurActif);
        }

        SDL_RenderPresent(renderer);
        if ((!J1.alive) || (!J2.alive)) { SDL_Delay(2000); running = 0; }
    }

    libererJoueur(&J1); libererJoueur(&J2);
    if (font) TTF_CloseFont(font); 
    SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window);
    TTF_Quit(); IMG_Quit(); SDL_Quit();
    return 0;
}
