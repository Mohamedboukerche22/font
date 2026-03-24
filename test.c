#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "font.h"

#ifndef FONT_H
#error "font.h NOT included!"
#endif


#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define BLOCK_SIZE 8 

int getCharIndex(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    if (c == ' ') return -1; 
    return -1; 
}


void drawChar(SDL_Renderer* renderer, char c, int x, int y, SDL_Color color) {
    int index = getCharIndex(c);
    if (index < 0) return; 
    
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    for (int row = 0; row < 8; row++) {
        unsigned char byte = font[index][row];
        for (int col = 0; col < 8; col++) {
            if (byte & (1 << (7 - col))) {
                SDL_RenderDrawPoint(renderer, x + col, y + row);
            }
        }
    }
}


void drawText(SDL_Renderer* renderer, const char* text, int x, int y, SDL_Color color) {
    int currentX = x;
    int currentY = y;
    
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '\n') {
            currentX = x;
            currentY += 10; 
            continue;
        }
        
        drawChar(renderer, text[i], currentX, currentY, color);
        currentX += 9; 
    }
}


typedef struct {
    SDL_Rect rect;
    SDL_Color normalColor;
    SDL_Color hoverColor;
    bool isHovered;
    char text[50];
} Button;


void initButton(Button* button, int x, int y, int w, int h, const char* text) {
    button->rect.x = x;
    button->rect.y = y;
    button->rect.w = w;
    button->rect.h = h;
    button->normalColor = (SDL_Color){70, 130, 200, 255};
    button->hoverColor = (SDL_Color){100, 160, 230, 255};
    button->isHovered = false;
    strcpy(button->text, text);
}


void updateButton(Button* button, int mouseX, int mouseY) {
    button->isHovered = (mouseX >= button->rect.x && 
                         mouseX <= button->rect.x + button->rect.w &&
                         mouseY >= button->rect.y && 
                         mouseY <= button->rect.y + button->rect.h);
}


void drawButton(SDL_Renderer* renderer, Button* button) {
   
    if (button->isHovered) {
        SDL_SetRenderDrawColor(renderer, 
            button->hoverColor.r, 
            button->hoverColor.g, 
            button->hoverColor.b, 
            255);
    } else {
        SDL_SetRenderDrawColor(renderer, 
            button->normalColor.r, 
            button->normalColor.g, 
            button->normalColor.b, 
            255);
    }
    
   
    SDL_RenderFillRect(renderer, &button->rect);
    
  
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &button->rect);
    
  
    SDL_Color textColor = {255, 255, 255, 255};
    int textWidth = strlen(button->text) * 9;  // Each char is 8px + 1 spacing
    int textX = button->rect.x + (button->rect.w - textWidth) / 2;
    int textY = button->rect.y + (button->rect.h - 8) / 2;
    drawText(renderer, button->text, textX, textY, textColor);
}

int main(int argc, char* argv[]) {
 
    SDL_Window* window = SDL_CreateWindow("Moha's game - Welcome -",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Renderer could not be created! Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    // Create buttons
    Button startButton;
    initButton(&startButton, SCREEN_WIDTH/2 - 100, 250, 200, 60, "START");
    
    Button quitButton;
    initButton(&quitButton, SCREEN_WIDTH/2 - 100, 350, 200, 60, "QUIT");
    
    bool running = true;
    SDL_Event event;
    int mouseX, mouseY;
    
    while (running) {
        SDL_GetMouseState(&mouseX, &mouseY);

        updateButton(&startButton, mouseX, mouseY);
        updateButton(&quitButton, mouseX, mouseY);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (startButton.isHovered) {
                    printf("START GAME clicked!\n");
                    startButton.normalColor = (SDL_Color){100, 200, 100, 255};
                    SDL_Delay(100);
                    startButton.normalColor = (SDL_Color){70, 130, 200, 255};
                }
                if (quitButton.isHovered) {
                    printf("QUIT clicked!\n");
                    running = false;
                }
            }

            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
        }
 
        SDL_SetRenderDrawColor(renderer, 30, 30, 50, 255);
        SDL_RenderClear(renderer);

        SDL_Color titleColor = {255, 255, 0, 255}; 
        int titleWidth = 6 * 9;
        drawText(renderer, "Moha's game", SCREEN_WIDTH/2 - titleWidth/2, 100, titleColor);
        
        SDL_Color subColor = {200, 200, 200, 255};
        int subWidth = 11 * 9; 
        drawText(renderer, "Hello world", SCREEN_WIDTH/2 - subWidth/2, 150, subColor);

        drawButton(renderer, &startButton);
        drawButton(renderer, &quitButton);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}
