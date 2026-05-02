#include "header.h"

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

int main(void)
{
    SDL_Window *window; SDL_Renderer *renderer; TTF_Font *font;
    Joueur J1, J2; Bullet bullets[MAX_BULLETS]; SDL_Event e;
    const Uint8 *keys;
    int running = 1, splitScreen = 1, joueurActif = 1, halfW = SCREEN_W / 2;

    SDL_Init(SDL_INIT_VIDEO); IMG_Init(IMG_INIT_PNG); TTF_Init();
    window = SDL_CreateWindow("Projet 1A - ESPRIT", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    font = TTF_OpenFont("assets/font.ttf", 24);

    initialiserJoueur(&J1, renderer, 100, GROUND_Y);
    initialiserJoueur(&J2, renderer, 1000, GROUND_Y);
    J2.facing = FACE_LEFT;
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
                if (e.key.keysym.scancode == SDL_SCANCODE_E && (splitScreen || joueurActif == 2)) 
                    tirerBullet(bullets, MAX_BULLETS, &J2, 2, now);
            }
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
                if (splitScreen || joueurActif == 1) tirerBullet(bullets, MAX_BULLETS, &J1, 1, now);
        }

        if (splitScreen || joueurActif == 1) 
            updateJoueur(&J1, keys, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP, now);
        if (splitScreen || joueurActif == 2) 
            updateJoueur(&J2, keys, SDL_SCANCODE_A, SDL_SCANCODE_D, SDL_SCANCODE_W, now);

        SDL_SetRenderDrawColor(renderer, 24, 24, 28, 255); SDL_RenderClear(renderer);

        if (splitScreen)
        {
            cam1.x = J1.posScreen.x - halfW / 2;
            if (cam1.x < 0) cam1.x = 0; 
            if (cam1.x > SCREEN_W - halfW) cam1.x = SCREEN_W - halfW;
            
            cam2.x = J2.posScreen.x - halfW / 2;
            if (cam2.x < 0) cam2.x = 0; 
            if (cam2.x > SCREEN_W - halfW) cam2.x = SCREEN_W - halfW;

            SDL_RenderSetViewport(renderer, &lView);
            renderJoueur(renderer, &J1, cam1); renderJoueur(renderer, &J2, cam1);
            gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, cam1, 1);
            afficherHUD(renderer, font, &J1, 1);

            SDL_RenderSetViewport(renderer, &rView);
            renderJoueur(renderer, &J1, cam2); renderJoueur(renderer, &J2, cam2);
            gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, cam2, 0);
            afficherHUD(renderer, font, &J2, 2);
        }
        else
        {
            SDL_RenderSetViewport(renderer, &fullView);
            camFull.x = (joueurActif == 1) ? (J1.posScreen.x - SCREEN_W / 2) : (J2.posScreen.x - SCREEN_W / 2);
            if (camFull.x < 0) camFull.x = 0;
            if (camFull.x > SCREEN_W - SCREEN_W) camFull.x = 0; // Boundary for single screen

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
