#include <stdio.h>
#include <stdlib.h>
#include "structs.h"

void initialize(Player *player1, Player *player2, Move **moves, int *moveCount
    , Pokemon **pokemons, int *pokemonCount, Type types[]);

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber);


void game(Player *player1, Player *player2) {
    int roundNumber = 1;
    RoundLog *history = NULL;
    int totalRounds = 0;

    while (1) {
        int p1Alive = 0, p2Alive = 0;
        for (int i = 0; i < 6; i++) {
            if (player1->pokemons[i].currentHP > 0) p1Alive = 1;
            if (player2->pokemons[i].currentHP > 0) p2Alive = 1;
        }

        if (!p1Alive || !p2Alive) {
            break;
        }

        //geçmiş diziyi büyütür, hata olursa kaybetmemek için temp kullandım
        RoundLog *temp = (RoundLog *)realloc(history, (totalRounds + 1) * sizeof(RoundLog));  
        if (temp == NULL) {
            printf("Error: Memory allocation failed for RoundLog!\n");
            free(history);  //önceki belleği temizle
            exit(1);
        }
        history = temp;

        playRound(player1, player2, &history[totalRounds], roundNumber);
        
        totalRounds++;
        roundNumber++;
    }

    printf("\n================ GAME OVER ================\n");
    if (player1->pokemons[player1->currentIndex].currentHP > 0) {
        printf("Winner: Player 1!\n");
    } else {
        printf("Winner: Player 2!\n");
    }

    printf("\n--- BATTLE HISTORY ---\n");
    for (int i = 0; i < totalRounds; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    printf("===========================================\n");

    free(history);
}

void freeMemory(Move *moves, Pokemon *pokemons) {
    free(moves);
    free(pokemons);
}

int main() {

    Type types[18];
    Move *moves = NULL;
    int moveCount = 0;
    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    Player player1, player2;
    
    initialize(&player1, &player2, &moves, &moveCount, &pokemons, &pokemonCount, types);  //sistemler
    
    game(&player1, &player2);  //oyun
    
    freeMemory(moves, pokemons);  //belleği temizle

    return 0;
}