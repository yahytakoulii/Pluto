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
    int running = 1, joueurActif = 1;

    SDL_Init(SDL_INIT_VIDEO); IMG_Init(IMG_INIT_PNG); TTF_Init();
    window = SDL_CreateWindow("Projet 1A - ESPRIT", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    font = TTF_OpenFont("assets/font.ttf", 24);

    initialiserJoueur(&J1, renderer, 100, GROUND_Y);
    initialiserJoueur(&J2, renderer, 100, GROUND_Y);
    J1.maxVies = 5;
    J1.vies = J1.maxVies;
    J1.speed = PLAYER_SPEED;
    J1.visible = 1;

    J2.maxVies = 8;
    J2.vies = J2.maxVies;
    J2.speed = PLAYER_SPEED + 2;
    J2.visible = 0;
    for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = 0;

    SDL_Rect fullView = {0, 0, SCREEN_W, SCREEN_H};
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
                    joueurActif = (joueurActif == 1) ? 2 : 1;
                    J1.visible = (joueurActif == 1);
                    J2.visible = (joueurActif == 2);
                }
                if (e.key.keysym.scancode == SDL_SCANCODE_E)
                {
                    Joueur *active = (joueurActif == 1) ? &J1 : &J2;
                    tirerBullet(bullets, MAX_BULLETS, active, joueurActif, now);
                }
            }
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
            {
                Joueur *active = (joueurActif == 1) ? &J1 : &J2;
                tirerBullet(bullets, MAX_BULLETS, active, joueurActif, now);
            }
        }

        if (joueurActif == 1)
            updateJoueur(&J1, keys, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP, now);
        else
            updateJoueur(&J2, keys, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP, now);

        SDL_SetRenderDrawColor(renderer, 24, 24, 28, 255); SDL_RenderClear(renderer);

        SDL_RenderSetViewport(renderer, &fullView);
        camFull.x = 0;
        camFull.y = 0;

        renderJoueur(renderer, &J1, camFull);
        renderJoueur(renderer, &J2, camFull);
        gererBullets(renderer, bullets, MAX_BULLETS, &J1, &J2, camFull, 1);
        afficherHUD(renderer, font, (joueurActif == 1 ? &J1 : &J2), joueurActif);

        SDL_RenderPresent(renderer);
        if ((joueurActif == 1 && !J1.alive) || (joueurActif == 2 && !J2.alive)) { SDL_Delay(2000); running = 0; }
    }

    libererJoueur(&J1); libererJoueur(&J2);
    if (font) TTF_CloseFont(font); 
    SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window);
    TTF_Quit(); IMG_Quit(); SDL_Quit();
    return 0;
}
