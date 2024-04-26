#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "enigme.h"

int main()
{
    TTF_Init();
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Surface *screen = NULL;
    image IMAGE, IMAGE_win, IMAGE_lose;
    Mix_Music *music = NULL;
    SDL_Event event;
    int boucle = 1;
    enigme e;
    e.numbr = 0;
    int input = 0;
    int boucleinput = 0;


    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) == -1)
    {
        printf("could not initialize SDL: %s.\n ", SDL_GetError());
        return -1;
    }

    screen = SDL_SetVideoMode(640, 480, 32, SDL_SWSURFACE | SDL_DOUBLEBUF);

    
    initialiser_win(&IMAGE_win);
    initialiser_lose(&IMAGE_lose);
    initialiser_audio(music);

    e.f = fopen("enigme.txt", "r");
    if (e.f == NULL)
    {
        printf("error txt !");
        fclose(e.f);
    }
    else
    {
        fgets(e.question, sizeof(e.question), e.f);
        fgets(e.r1, sizeof(e.r1), e.f);
        fgets(e.r2, sizeof(e.r2), e.f);
        fgets(e.r3, sizeof(e.r3), e.f);
	e.question[strcspn(e.question, "\n")] = '\0';
	e.r1[strcspn(e.r1, "\n")] = '\0';
	e.r2[strcspn(e.r2, "\n")] = '\0';
	e.r3[strcspn(e.r3, "\n")] = '\0';
        fscanf(e.f, "%d", &e.numbr);
        printf("\n correct response is : %d \n", e.numbr);

    }

    /*-*-*-*-*-*-*MENU*-*-*-*-*-*-*/

    srand(time(NULL));
    genererEnigme("enigme.txt", &e);
    while (boucle)
    {
        loadRandomBackground(&IMAGE);
        afficher_imageBMP(screen, IMAGE);
        afficherEnigme(screen, e);
        animate(screen, &e);
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_a)
                {
                    input = 1;
                }
                else if (event.key.keysym.sym == SDLK_b)
                {
                    input = 2;
                }
                else if (event.key.keysym.sym == SDLK_c)
                {
                    input = 3;
                }
		else if (event.key.keysym.sym == SDLK_ESCAPE)
		{
		    boucle = 0;
		}
                break;
            case SDL_QUIT:
                boucle = 0;
                break;
            }
        }

        if (input != 0)
        {
            if (input == e.numbr)
            {
                boucleinput = 1;
                while (boucleinput)
                {
                    while (SDL_PollEvent(&event))
                    {
                        switch (event.type)
                        {
                        case SDL_QUIT:
                            boucleinput = 0;
                            input = 0;
                            break;
                        }
                    }
                    afficher_win(screen, IMAGE_win);
                    SDL_Flip(screen);
                }
            }
            else
            {
                boucleinput = -1;
                while (boucleinput == -1)
                {
                    while (SDL_PollEvent(&event))
                    {
                        switch (event.type)
                        {
                        case SDL_QUIT:
                            boucleinput = 0;
                            input = 0;
                            break;
                        }
                    }
                    afficher_lose(screen, IMAGE_lose);
                    SDL_Flip(screen);
                }
            }
        }
        SDL_Flip(screen);
    }

    liberer_image(IMAGE);
    liberer_image(IMAGE_win);
    liberer_image(IMAGE_lose);
    liberer_musique(music);

    fclose(e.f);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
