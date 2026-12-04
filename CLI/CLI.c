#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 4 // Board 4*4
#define MAX_BOARDS (1 << 16) // 2^16

// Tabdil Adad be Bord
void numberToBoard(uint16_t number, uint8_t board[N][N]) {
	uint16_t blankOrFill = (1 << 16) -1;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
        	if(blankOrFill % 2 == 1) {
        		board[i][j] = number % 2;
            number /= 2;
            blankOrFill /= 2;
			}
			else if(blankOrFill % 2 == 0) {
				board[i][j] = 99;
				number /= 2;
				blankOrFill /= 2;
			}
            
        }
    }
}

// Chap Bord
void printBoard(uint8_t board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%s ", (board[i][j] == 1 ? "B" : "W"));
        }
        printf("\n");
    }
    printf("\n");
}

// Barresi Motasel boodan har rang
bool isConnected(uint8_t board[N][N], uint8_t color) {
    bool visited[N][N] = {false};
    uint8_t queue[N * N][2];
    uint16_t front = 0, rear = 0;
    int8_t directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    bool found = false;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == color) {
                queue[rear][0] = i;
                queue[rear][1] = j;
                rear++;
                visited[i][j] = true;
                found = true;
                break;
            }
        }
        if (found) break;
    }

    if (!found) return true;

    while (front < rear) {
        uint8_t x = queue[front][0];
        uint8_t y = queue[front][1];
        front++;

        for (int d = 0; d < 4; d++) {
            int8_t nx = x + directions[d][0];
            int8_t ny = y + directions[d][1];

            if (nx >= 0 && nx < N && ny >= 0 && ny < N && !visited[nx][ny] && board[nx][ny] == color) {
                queue[rear][0] = nx;
                queue[rear][1] = ny;
                rear++;
                visited[nx][ny] = true;
            }
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == color && !visited[i][j]) {
                return false;
            }
        }
    }

    return true;
}

// Barresi Motabar boodan har bord
bool isValidBoard(uint8_t board[N][N]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1; j++) {
            uint8_t sum = board[i][j] + board[i][j + 1] +
                          board[i + 1][j] + board[i + 1][j + 1];
            if (sum == 0 || sum == 4) return false;
        }
    }

    if (!isConnected(board, 1)) return false;

    if (!isConnected(board, 0)) return false;

    return true;
}

// Tolid farzandan
void generateChildren(uint16_t number, uint16_t children[], uint8_t *childCount) {
    *childCount = 0;
    for (uint8_t i = 0; i < 16; i++) {
        uint16_t mask = 1 << i;
        children[(*childCount)++] = number ^ mask;
    }
}

// BFS
void bfs(uint16_t number) {
    bool *visited = (bool *)calloc(MAX_BOARDS, sizeof(bool));
    uint16_t *queue = (uint16_t *)malloc(MAX_BOARDS * sizeof(uint16_t));
    uint16_t front = 0, rear = 0;
    uint16_t extractedBoards = 0;
    uint16_t validBoards = 0;

    if (!visited || !queue) {
        printf("Memory allocation failed!\n");
        return;
    }

    queue[rear++] = number;
    visited[number] = true;

    while (front < rear) {
        uint16_t current = queue[front++];
        extractedBoards++;

        uint8_t board[N][N];
        
        numberToBoard(current, board);

        if (isValidBoard(board)) {
            validBoards++;
            printf("\nValid Board %d:\n\n", validBoards);
            printBoard(board);
        }
        uint16_t children[16];
        uint8_t childCount;
        generateChildren(current, children, &childCount);

        for (uint8_t i = 0; i < childCount; i++) {
            if (!visited[children[i]]) {
                queue[rear++] = children[i];
                visited[children[i]] = true;
            }
        }
    }
    printf("Total extracted boards: %d\n", extractedBoards);
    printf("Total valid boards: %d\n", validBoards);

    free(visited);
    free(queue);
}

int main() {
    uint8_t board[N][N] = {0};
    uint16_t start = 0;
    uint16_t blankOrFill = 0;

    printf("The valid boards: \n");
    bfs(start);

    return 0;
}