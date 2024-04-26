#include <stdlib.h>
#include <stdio.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "enigme.h" 

void loadRandomBackground(image *image) {
    char *backgrounds[] = {"bg1.png", "bg2.png", "bg3.png"};
    int numBackgrounds = 3;
    int randomIndex = rand() % numBackgrounds;
    image->url = backgrounds[randomIndex];
    image->img = IMG_Load(image->url);
    SDL_Delay(1000);
    image->pos_img_ecran.x=-540;
    image->pos_img_ecran.y=-450;
    image->pos_img_affiche.x=0;
    image->pos_img_affiche.y=0;
    image->pos_img_affiche.h=521;
    image->pos_img_affiche.w=595;
    if (image->img == NULL) {
        printf("BG image load err: %s\n", SDL_GetError());
    }
}

void initialiser_win(image *w_l) {
    w_l->url="head.png";
    w_l->img=IMG_Load(w_l->url);
    if (w_l->img == NULL) {
        printf("unable to load background image %s ",SDL_GetError());
        return;
    }
    w_l->pos_img_ecran.x=0;
    w_l->pos_img_ecran.y=0;
    w_l->pos_img_ecran.w=200;
    w_l->pos_img_ecran.h=200;
    w_l->pos_img_affiche.x=0;
    w_l->pos_img_affiche.y=0;
    w_l->pos_img_affiche.w=0;
    w_l->pos_img_affiche.h=0;
}

void initialiser_lose(image *w_l) {
    w_l->url="hurts.png";
    w_l->img=IMG_Load(w_l->url);
    if (w_l->img == NULL) {
        printf("unable to load background image %s ",SDL_GetError());
        return;
    }
    w_l->pos_img_ecran.x=0;
    w_l->pos_img_ecran.y=0;
    w_l->pos_img_ecran.w=200;
    w_l->pos_img_ecran.h=200;
    w_l->pos_img_affiche.x=0;
    w_l->pos_img_affiche.y=0;
    w_l->pos_img_affiche.w=0;
    w_l->pos_img_affiche.h=0;
}

void afficher_imageBMP(SDL_Surface *screen, image image) {
    SDL_BlitSurface(image.img, NULL, screen, &image.pos_img_ecran);
}

void afficher_win(SDL_Surface *screen, image image) {
    SDL_BlitSurface(image.img, NULL, screen, &image.pos_img_ecran);
}

void afficher_lose(SDL_Surface *screen, image image) {
    SDL_BlitSurface(image.img, NULL, screen, &image.pos_img_ecran);
}

void liberer_image(image image) {
    SDL_FreeSurface(image.img);
}

void initialiser_audio(Mix_Music *music) {
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) == -1) {
        printf("%s", SDL_GetError());
    }
    music = Mix_LoadMUS("happy.mp3");
    Mix_PlayMusic(music, -1);
    Mix_VolumeMusic(MIX_MAX_VOLUME / 3.5);
}

void liberer_musique(Mix_Music *music) {
    Mix_FreeMusic(music);
}

void afficherEnigme(SDL_Surface* screen, enigme e ) {
    SDL_Colour text_color, q_text_color;
    SDL_Surface* questionsurface;
    SDL_Surface* r1surface;
    SDL_Surface* r2surface;
    SDL_Surface* r3surface;
    SDL_Rect questionpos;
    SDL_Rect r1pos;
    SDL_Rect r2pos;
    SDL_Rect r3pos;
    TTF_Font* font = NULL;
    int font_loaded = 0;
    while (!font_loaded) {
        font = TTF_OpenFont("MontserratAlternates-Black.otf", 30);
        if (font == NULL) {
            printf("Could not load font. Retrying in 1 second...\n");
            SDL_Delay(1000);
        } else {
            font_loaded = 1;
        }
    }
    text_color.r = 255;
    text_color.g = 255;
    text_color.b = 255;
    questionsurface = TTF_RenderText_Blended(font, e.question, text_color);
    r1surface = TTF_RenderText_Blended(font, e.r1, text_color);
    r2surface = TTF_RenderText_Blended(font, e.r2, text_color);
    r3surface = TTF_RenderText_Blended(font, e.r3, text_color);
    questionpos.x = 20;
    questionpos.y = 30;
    r1pos.x = 70;
    r1pos.y = 120;
    r2pos.x = 70;
    r2pos.y = 150;
    r3pos.x = 70;
    r3pos.y = 180;
    SDL_BlitSurface(questionsurface, NULL, screen, &questionpos);
    SDL_BlitSurface(r1surface, NULL, screen, &r1pos);
    SDL_BlitSurface(r2surface, NULL, screen, &r2pos);
    SDL_BlitSurface(r3surface, NULL, screen, &r3pos);
    SDL_Flip(screen);
    TTF_CloseFont(font);
    SDL_FreeSurface(questionsurface);
    SDL_FreeSurface(r1surface);
    SDL_FreeSurface(r2surface);
    SDL_FreeSurface(r3surface);
}

void genererEnigme(char* filename, enigme* e) {
    FILE* fp = fopen(filename, "r");
    int random_question_index = rand() % 3 + 1;
    int current_question_index = 0;
    char line[500];
    while (fgets(line, sizeof(line), fp)) {
        switch (current_question_index % 5) {
            case 0:
                strcpy(e->question, line);
                break;
            case 1:
                strcpy(e->r1, line);
                break;
            case 2:
                strcpy(e->r2, line);
                break;
            case 3:
                strcpy(e->r3, line);
                break;
            case 4:
                if (current_question_index / 5 == random_question_index - 1) {
                    e->numbr = atoi(line);
                    fclose(fp);
                    return;
                }
                break;
        }
        current_question_index++;
    }
    fclose(fp);
}

void animate(SDL_Surface *screen, enigme *e) {
    int frame = 0;
    char *image_names[3] = {"frame1.png", "frame2.png", "frame3.png"};
    for (int i = 0; i < 3; i++) {
        e->images[i].url = image_names[i];
        e->images[i].img = IMG_Load(image_names[i]);
        e->images[i].pos_img_affiche.x = 0;
        e->images[i].pos_img_affiche.y = 600;
        e->images[i].pos_img_ecran.x = 356;
        e->images[i].pos_img_ecran.y = 14;
    }
    while (frame < 3) {
        SDL_BlitSurface(e->images[frame].img, NULL, screen, &e->images[frame].pos_img_ecran);
        SDL_Flip(screen);
        SDL_Delay(280);
        SDL_FreeSurface(e->images[frame].img);
        frame++;
    }
}

