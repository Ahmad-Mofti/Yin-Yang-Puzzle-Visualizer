#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define N 4
#define BOARD_SIZE 16
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define BUTTON_WIDTH 150
#define BUTTON_HEIGHT 40
#define BUTTON_SPACING 10
#define MAX_VALID_BOARDS 96


void generateValidBoards(uint32_t *validBoards, int *validBoardCount);
void drawBoard(SDL_Renderer *renderer, uint32_t board);
void drawButtons(SDL_Renderer *renderer, TTF_Font *font, int validBoardCount, int selectedIndex, int offset);
bool bfs(uint32_t board, bool *visited, bool isBlack, int start);
bool isConnectedForColor(uint32_t board, bool isBlack);
bool isConnected(uint32_t board);
bool hasNo2x2(uint32_t board);
bool isValidBoard(uint32_t board);

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window *window = SDL_CreateWindow("Yin Yang", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    TTF_Font *font = TTF_OpenFont("DejaVuSans.ttf", 24);
    if (!font) {
        printf("Failed to load font: %s\n", TTF_GetError());
        return 1;
    }

    uint32_t validBoards[MAX_VALID_BOARDS];
    int validBoardCount = 0;
    generateValidBoards(validBoards, &validBoardCount);

    int selectedIndex = 0;
    int offset = 0;
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                int mouseX = event.button.x;
                int mouseY = event.button.y;
                for (int i = 0; i < validBoardCount; i++) {
                    int y = 50 + i * (BUTTON_HEIGHT + BUTTON_SPACING) - offset;
                    SDL_Rect buttonRect = {650, y, BUTTON_WIDTH, BUTTON_HEIGHT};
                    if (SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &buttonRect)) {
                        selectedIndex = i;
                    }
                }
            } else if (event.type == SDL_MOUSEWHEEL) {
                offset -= event.wheel.y * (BUTTON_HEIGHT + BUTTON_SPACING);
                int maxOffset = (validBoardCount * (BUTTON_HEIGHT + BUTTON_SPACING)) - SCREEN_HEIGHT + 50;
                if (offset < 0) offset = 0;
                if (offset > maxOffset) offset = maxOffset;
            }
        }

        SDL_SetRenderDrawColor(renderer, 185, 229, 232, 255);
        SDL_RenderClear(renderer);
        drawBoard(renderer, validBoards[selectedIndex]);
        drawButtons(renderer, font, validBoardCount, selectedIndex, offset);
        SDL_RenderPresent(renderer);
    }

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}

bool bfs(uint32_t board, bool *visited, bool isBlack, int start) {
    int queue[BOARD_SIZE], front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = true;

    while (front < rear) {
        int current = queue[front++];
        int row = current / N, col = current % N;

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int d = 0; d < 4; d++) {
            int newRow = row + directions[d][0];
            int newCol = col + directions[d][1];
            int newIndex = newRow * N + newCol;

            if (newRow >= 0 && newRow < N && newCol >= 0 && newCol < N) {
                if (((board & (1 << newIndex)) != 0) == isBlack && !visited[newIndex]) {
                    visited[newIndex] = true;
                    queue[rear++] = newIndex;
                }
            }
        }
    }

    return true;
}

bool isConnectedForColor(uint32_t board, bool isBlack) {
    bool visited[BOARD_SIZE] = {false};
    int start = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (((board & (1 << i)) != 0) == isBlack) {
            start = i;
            break;
        }
    }

    if (start == -1) return true;
    bfs(board, visited, isBlack, start);

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (((board & (1 << i)) != 0) == isBlack && !visited[i]) {
            return false;
        }
    }

    return true;
}

bool isConnected(uint32_t board) {
    return isConnectedForColor(board, true) && isConnectedForColor(board, false);
}

bool hasNo2x2(uint32_t board) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1; j++) {
            int topLeft = i * N + j;
            int topRight = topLeft + 1;
            int bottomLeft = topLeft + N;
            int bottomRight = bottomLeft + 1;

            int sum = 0;
            sum += (board & (1 << topLeft)) ? 1 : 0;
            sum += (board & (1 << topRight)) ? 1 : 0;
            sum += (board & (1 << bottomLeft)) ? 1 : 0;
            sum += (board & (1 << bottomRight)) ? 1 : 0;

            if (sum == 0 || sum == 4) return false;
        }
    }
    return true;
}

bool isValidBoard(uint32_t board) {
    return isConnected(board) && hasNo2x2(board);
}

void generateValidBoards(uint32_t *validBoards, int *validBoardCount) {
    uint32_t initialBoard = 0;
    uint32_t queue[1 << BOARD_SIZE];
    bool visited[1 << BOARD_SIZE] = {false};
    int front = 0, rear = 0;

    queue[rear++] = initialBoard;
    visited[initialBoard] = true;

    while (front < rear) {
        uint32_t current = queue[front++];

        if (isValidBoard(current)) {
            validBoards[(*validBoardCount)++] = current;
            if (*validBoardCount >= MAX_VALID_BOARDS) break;
        }

        for (int i = 0; i < BOARD_SIZE; i++) {
            if (!(current & (1 << i))) {
                uint32_t child = current | (1 << i);
                if (!visited[child]) {
                    visited[child] = true;
                    queue[rear++] = child;
                }
            }
        }
    }
}

void drawBoard(SDL_Renderer *renderer, uint32_t board) {
    int cellSize = 150;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            SDL_Rect cell = {j * cellSize, i * cellSize, cellSize, cellSize};
            if (board & (1 << (i * N + j))) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            }
            SDL_RenderFillRect(renderer, &cell);
            SDL_SetRenderDrawColor(renderer, 169, 169, 169, 255);
            SDL_RenderDrawRect(renderer, &cell);
        }
    }
}

void drawButtons(SDL_Renderer *renderer, TTF_Font *font, int validBoardCount, int selectedIndex, int offset) {
    for (int i = 0; i < validBoardCount; i++) {
        int y = 50 + i * (BUTTON_HEIGHT + BUTTON_SPACING) - offset;
        if (y + BUTTON_HEIGHT >= 0 && y <= SCREEN_HEIGHT) {
            SDL_Rect buttonRect = {650, y, BUTTON_WIDTH, BUTTON_HEIGHT};
            if (i == selectedIndex) {
                SDL_SetRenderDrawColor(renderer,122, 178, 211, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 74, 98, 138, 255);
            }
            SDL_RenderFillRect(renderer, &buttonRect);
            SDL_SetRenderDrawColor(renderer, 74, 98, 138, 255);
            SDL_RenderDrawRect(renderer, &buttonRect);

            SDL_Color textColor = {255, 255, 255, 255};
            char label[20];
            snprintf(label, sizeof(label), " Board %d", i + 1);

            SDL_Surface *textSurface = TTF_RenderText_Solid(font, label, textColor);
            SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FreeSurface(textSurface);

            int textWidth = 0, textHeight = 0;
            SDL_QueryTexture(textTexture, NULL, NULL, &textWidth, &textHeight);
            SDL_Rect textRect = {650 + (BUTTON_WIDTH - textWidth) / 2, y + (BUTTON_HEIGHT - textHeight) / 2, textWidth, textHeight};
            SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
            SDL_DestroyTexture(textTexture);
        }
    }
}