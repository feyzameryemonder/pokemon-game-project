#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "structs.h"


int calculateDistance(Position p1, Position p2){
    int dX = abs(p1.x - p2.x);
    int dY = abs(p1.y - p2.y);

    return dX + dY;
}


void printBoard(Player p1, Player p2) {
    char board[10][10];

    // Tahtayı boşluklarla (.) doldur
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i][j] = '.';
        }
    }

    // Tahtayı ekrana yazdır
    printf("\n--- BOARD (10x10) ---\n");
    printf("  0 1 2 3 4 5 6 7 8 9\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", i);
        for (int j = 0; j < 10; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("---------------------------\n");

    Pokemon pokemon1 = p1.pokemons[p1.currentIndex];
    Pokemon pokemon2 = p2.pokemons[p2.currentIndex];

    printf("\nPlayer 1: %s\n", pokemon1.name);
    printf("HP: %d/%d\n", pokemon1.currentHP, pokemon1.maxHP);
    printf("Position: (%d, %d)\n", p1.position.x, p1.position.y);

    printf("\nPlayer 2: %s\n", pokemon2.name);
    printf("HP: %d/%d\n", pokemon2.currentHP, pokemon2.maxHP);
    printf("Position: (%d, %d)\n", p2.position.x, p2.position.y);

    printf("\nDistance: %d\n",
       calculateDistance(p1.position, p2.position));
    
}


double getTypeMultiplier(Type attackType, Type defenseType) {  //yardımcı fonks

    //Saldırı türünün effects dizisini dolaşır.
    //Savunmacının türünü bulursa ilgili çarpanı döndürür.
    //Bulamazsa varsayılan olarak 1.0 döndürür.

    for (int i = 0; i < 19; i++) {
        if (strcmp(attackType.effects[i].defName,
                   defenseType.name) == 0) {

            return attackType.effects[i].multiplier;
        }
    }
    return 1.0;
}

//yardımcı fonks
void performAttack(Pokemon *attacker, Pokemon *defender, Move *move, Position attackerPosition, Position defenderPosition){

    int distance = calculateDistance(attackerPosition, defenderPosition);

    if (distance > move->range) {
        printf("%s is out of range! (distance %d, range %d)\n",
               move->name, distance, move->range);
        return;
    }

    double attack;
    double defense;

    if (move->category == Physical) {
        attack = attacker->attack;
        defense = defender->defense;
    }
    else {
        attack = attacker->spAtk;
        defense = defender->spDef;
    }

    double typeEffect1 = getTypeMultiplier(move->type, defender->types[0]);
    double typeEffect2 = getTypeMultiplier(move->type, defender->types[1]);

    double stab = 1.0;

    if (strcmp(move->type.name, attacker->types[0].name) == 0 ||
        strcmp(move->type.name, attacker->types[1].name) == 0) {
        stab = 1.5;
    }

    if (defense == 0) {
        printf("Cannot calculate damage: defense is zero!\n");
        return;
    }

    double damage = move->power * (attack / defense) * typeEffect1 * typeEffect2 * stab;

    defender->currentHP -= (int)damage;

    printf("%s used %s! Damage: %d\n",
           attacker->name, move->name, (int)damage);
}

void switchToNextPokemon(Player *player) {  //yardımcı fonks

    int current = player->currentIndex;

    for (int i = 1; i <= 6; i++) {

        int nextIndex = (current + i) % 6;

        if (player->pokemons[nextIndex].currentHP > 0) {
            player->currentIndex = nextIndex;
            printf("%s is now active!\n",
                   player->pokemons[nextIndex].name);
            return;
        }
    }
}


void applyDamage(Player *player1, Player *player2, int action1, int action2, int moveIndex1, int moveIndex2){
    
    Pokemon *pokemon1 = &player1->pokemons[player1->currentIndex];
    Pokemon *pokemon2 = &player2->pokemons[player2->currentIndex];

    Move *move1 = NULL;
    Move *move2 = NULL;

    if (action1 == 1) {
    move1 = &pokemon1->moves[moveIndex1];
    }

    if (action2 == 1) {
    move2 = &pokemon2->moves[moveIndex2];
    }

        if (action1 == 1 && action2 == 1) {

        if (pokemon1->speed >= pokemon2->speed) {
            performAttack(pokemon1, pokemon2, move1, player1->position, player2->position);

            if (pokemon2->currentHP >= 0) {
            performAttack(pokemon2, pokemon1, move2, player2->position, player1->position);
        }
        }
        else {
             performAttack(pokemon2, pokemon1, move2, player2->position, player1->position);

        if (pokemon1->currentHP >= 0) {
            performAttack(pokemon1, pokemon2, move1, player1->position, player2->position);
        }
    
        }

    }
    else if (action1 == 1) {
        performAttack(pokemon1, pokemon2, move1, player1->position, player2->position);
    }
    else if (action2 == 1) {
        performAttack(pokemon2, pokemon1, move2, player2->position, player1->position);
    }

    if (pokemon1->currentHP < 0) {
    switchToNextPokemon(player1);
    }

    if (pokemon2->currentHP < 0) {
    switchToNextPokemon(player2);
    }
}


void changePokemon(Player *player) {  //yardımcı fonks

    printf("\nAvailable Pokemons:\n");

    for (int i = 0; i < 6; i++) {

        if (player->pokemons[i].currentHP > 0) {
            printf("%d. %s (HP: %d/%d)\n", i + 1, player->pokemons[i].name,
                   player->pokemons[i].currentHP,
                   player->pokemons[i].maxHP);
        }
    }

    int choice;

    printf("Choose a Pokemon (1-6): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player->pokemons[choice - 1].currentHP <= 0 ||
           choice - 1 == player->currentIndex) {

        printf("Invalid choice! Choose another Pokemon: ");
        scanf("%d", &choice);
    }

    player->currentIndex = choice - 1;  //current indexi güncelle

    printf("%s is now active!\n", player->pokemons[player->currentIndex].name);

}


int selectMove(Player *player) {  //yardımcı fonks, saldırıyı seçiyo

    Pokemon *pokemon = &player->pokemons[player->currentIndex];

    printf("\nAvailable attacks for %s:\n", pokemon->name);

    for (int i = 0; i < 4; i++) {
        printf("%d. %s (Range: %d, Power: %d)\n", i + 1,
               pokemon->moves[i].name,
               pokemon->moves[i].range,
               pokemon->moves[i].power);
    }

    int choice;

    printf("Choose an attack (1-4): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 4) {
        printf("Invalid choice! Choose an attack between 1 and 4: ");
        scanf("%d", &choice);
    }

    return choice - 1;
}


void movePokemon(Player *player, Player *opponent, int cancelIfOccupied) { //yardımcı fonks, pokemon hareketi için

    int newX, newY;

    while (1) {

        printf("Enter new X and Y coordinates (0-9): ");
        scanf("%d %d", &newX, &newY);

        if (newX < 0 || newX > 9 || newY < 0 || newY > 9) {
            printf("Invalid position! Coordinates must be between 0 and 9.\n");
        }
        else {

            int distance = calculateDistance(
                player->position,
                (Position){newX, newY}
            );

            if (newX == opponent->position.x &&
                newY == opponent->position.y) {

                if (cancelIfOccupied == 1) {
                    printf("Movement cancelled! The target position is occupied.\n");
                    return;
                }
                else {
                    printf("You cannot move to the opponent's position!\n");
                }
            }

            else if (distance < 1 || distance > 3) {
                printf("Invalid movement! You can move 1 to 3 squares.\n");
            }

            else {
                player->position.x = newX;
                player->position.y = newY;

                printf("Pokemon moved to (%d, %d).\n", newX, newY);
                break;
            }
        }
    }
}


void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber) {

    printBoard(*player1, *player2);   //print board

    // player 1 hamlesini al
    int action1;  //player 1 action tutucak

    printf("\nPlayer 1, choose your action:\n");
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");

    scanf("%d", &action1);

    while (action1 < 1 || action1 > 3) {
    printf("Invalid choice! Please choose 1, 2 or 3: ");
    scanf("%d", &action1);
    }

    // player 2 hamlesini al
    int action2;  //player 2 action tutucak

    printf("\nPlayer 2, choose your action:\n");
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");

    scanf("%d", &action2);

    while (action2 < 1 || action2 > 3) {
    printf("Invalid choice! Please choose 1, 2 or 3: ");
    scanf("%d", &action2);
    }

    if (action1 == 2) {  //pokemon değişimleri
    changePokemon(player1);
    }

    if (action2 == 2) {
        changePokemon(player2);
    }

    if (action1 == 3 && action2 == 3) {  //hareket seçildiyse

        Pokemon *pokemon1 = &player1->pokemons[player1->currentIndex];
        Pokemon *pokemon2 = &player2->pokemons[player2->currentIndex];

        if (pokemon1->speed >= pokemon2->speed) {
            movePokemon(player1, player2, 0);
            movePokemon(player2, player1, 1);
        }
        else {
            movePokemon(player2, player1, 0);
            movePokemon(player1, player2, 1);
        }

    }
    else if (action1 == 3) {
        movePokemon(player1, player2, 0);
    }
    else if (action2 == 3) {
        movePokemon(player2, player1, 0);
    }

    int moveIndex1 = -1;
    int moveIndex2 = -1;

    if (action1 == 1) {
        moveIndex1 = selectMove(player1);
    }

    if (action2 == 1) {
        moveIndex2 = selectMove(player2);
    }

    applyDamage(player1, player2, action1, action2, moveIndex1, moveIndex2);  //saldırıları uygula

    log->roundNumber = roundNumber;  // RoundLog güncelle

    snprintf(log->summary, sizeof(log->summary),
         "Player 1: %s, Player 2: %s",
         player1->pokemons[player1->currentIndex].name,
         player2->pokemons[player2->currentIndex].name);
}
