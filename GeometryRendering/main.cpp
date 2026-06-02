#include <iostream>
#include <SDL.h>
#include <SDL_image.h>

int SCREEN_WIDTH = 640;
int SCREEN_HEIGHT = 480;

SDL_Window* window = nullptr;

SDL_Renderer* renderer = nullptr;

SDL_Texture* texture = nullptr;

bool Init();
void close();
void handleEvents();

/*
Initializes the window, renderer, and image loading
*/
bool Init() {
    bool success = true;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "\nSDL could not initialize! SDL_ERROR: " << SDL_GetError();
        success = false;
    }
    else
    {
        //Create window:              {WINDOW NAME}             {X Pos}                  {Y Pos}            {X Width}     {Y Width}   {Creation Flags: Display Window Upon Creation, Allow Window to be Resized}
        window = SDL_CreateWindow("Geometry Rendering", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

        //If successful, SDL_CreateWindow initializes a SDL_Window, otherwise returns NULL
        if (window == nullptr)
        {
            std::cerr << "\nWindow could not be created! SDL_ERROR: " << SDL_GetError();
            success = false;
        }
        else
        {
            /*
            Now we initialize the renderer
            */
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
            if (renderer == nullptr) {
                std::cerr << "\nRenderer could not be created! SDL Error: " << SDL_GetError();
                success = false;

            }
            else {
                //Initialize render color (initial window color)
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

                /*
                Finally we must initialize the SDL_image loading
                */
                int imgFlags = IMG_INIT_PNG;
                if (!(IMG_Init(imgFlags) & imgFlags))
                {
                    std::cerr << "\nSDL_image could not initialize! SDL_image Error: " << IMG_GetError();
                    success = false;
                }
            }

        }
    }

    return success;
}

int main(int argc, char* args[])
{
    if (!Init()) {
        std::cerr << "\nError Initializing Window";
    }
    else {
        handleEvents();
    }
    close();

    return 0;
}

void handleEvents() {
    /*
    Event handling loop. each event gets read into e
    */
    SDL_Event e;
    bool quit = false;
    //basic quit (game) loop
    while (quit == false) {
        /*
        SDL_PollEvent() reads in the last event that was recorded by the program
        This loop is saying "While the number of queued events is != 0..."
        This prevents the loop from running excessively in the case that there are
        no events to handle
        */
        while (SDL_PollEvent(&e) != 0) {
            /*
            SDL_QUIT means hitting the "X" button on the window, if the quit flag isn't
            set to true, the program wont be able to close by clicking it, which is slightly
            humorous.
            */
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            //Checks if the event type is a WINDOWEVENT type
            else if (e.type == SDL_WINDOWEVENT) {
                //Checks if the event is specifically of resizing the window
                if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    //SDL_GetWindowSize
                    SDL_GetWindowSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);
                }
            }
        }

        //Background Color (Gets applied upon SDL_RenderClear)
        SDL_SetRenderDrawColor(renderer, 255,255,255,255);
        //Clear Screen
        SDL_RenderClear(renderer);

        //                          x                   y               w                   h
        SDL_Rect fillRect = { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
        /*
        Prior to rendering, the draw color must be set each time with SDL_SetRenderDrawColor
        */
        SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
        //SDL_RenderFillRect Renders a filled-in rect.
        SDL_RenderFillRect(renderer, &fillRect);

        SDL_Rect outlineRect = { SCREEN_WIDTH / 6, SCREEN_HEIGHT / 6, SCREEN_WIDTH * 2 / 3, SCREEN_HEIGHT * 2 / 3 };
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        //SDL_RenderDrawRect renders an outlined rect.
        SDL_RenderDrawRect(renderer, &outlineRect);

        SDL_SetRenderDrawColor(renderer, 200, 200, 150, 255);
        //SDL_RenderDrawLine creates a line
        //                 renderer  x1      y1                   x2               y2
        SDL_RenderDrawLine(renderer, 0, SCREEN_HEIGHT / 2, SCREEN_WIDTH, SCREEN_HEIGHT / 2);


        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        for (int i = 0; i < SCREEN_HEIGHT; i += 4)
        {
            //Draws a dot
            //                    renderer,       x           y
            //SDL_RenderDrawPoint(renderer, SCREEN_WIDTH / 2, i);

            SDL_RenderDrawLine(renderer, SCREEN_WIDTH / 2, i, i, 0);
        }

        //Update screen
        SDL_RenderPresent(renderer);
    }
}

void close() {

    //Destroy texture
    SDL_DestroyTexture(texture);
    texture = nullptr;

    //Destroy renderer
    SDL_DestroyRenderer(renderer);
    renderer = nullptr;

    //Destroy window
    SDL_DestroyWindow(window);
    window = nullptr;

    //Quit SDL subsystems
    SDL_Quit();
    IMG_Quit();
}

