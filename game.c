#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "structs.h"

int calculateDistance(Position p1, Position p2){
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

void printBoard(Player p1, Player p2, int roundNumber) {
    char board[10][10];

    for (int i = 0; i < 10; i++) {  // tahtayı boşluklarla (.) doldur
        for (int j = 0; j < 10; j++) {
            board[i][j] = '.';
        }
    }

    int x1 = p1.position.x;  //playerları yerleştir
    int y1 = p1.position.y;
    int x2 = p2.position.x;
    int y2 = p2.position.y;

    board[y1][x1] = '1';
    board[y2][x2] = '2';

    printf("\n--- ROUND %d ---\n", roundNumber);
    printf("\n--- BOARD (10x10) ---\n");  //tahtayı yazdır
    printf("\n  0 1 2 3 4 5 6 7 8 9\n");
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

    printf("\nPlayer 1: %s\n", pokemon1.name);  //oyuncu bilgileri
    printf("HP: %d/%d\n", pokemon1.currentHP, pokemon1.maxHP);
    printf("Position: (%d, %d)\n", p1.position.x, p1.position.y);

    printf("\nPlayer 2: %s\n", pokemon2.name);
    printf("HP: %d/%d\n", pokemon2.currentHP, pokemon2.maxHP);
    printf("Position: (%d, %d)\n", p2.position.x, p2.position.y);

    printf("\nDistance: %d\n", calculateDistance(p1.position, p2.position));
    
}

//yardımcı fonksiyonlar

void addToLog(RoundLog *log, const char *text) {  //summary içine yeni bir olay ekler

    int currentLength = strlen(log->summary);
    int textLength = strlen(text);
    int separatorLength = 0;

    if (currentLength > 0) {
        separatorLength = 3;
    }

    if (currentLength + separatorLength + textLength >= 200) {
        return;
    }

    if (separatorLength > 0) {
        strcat(log->summary, " | ");
    }

    strcat(log->summary, text);
}


double getTypeMultiplier(Type attackType, Type defenseType) { 
    //saldırının savunma türünü bulursa ilgili çarpanı döndürür, bulamazsa 1.0
    for (int i = 0; i < 19; i++) {
        if (strcmp(attackType.effects[i].defName, defenseType.name) == 0) {
            return attackType.effects[i].multiplier;
        }
    }
    return 1.0;
}


void performAttack(Pokemon *attacker, Pokemon *defender, Move *move, Position attackerPosition, 
    Position defenderPosition, RoundLog *log){
    char text[160];

    int distance = calculateDistance(attackerPosition, defenderPosition);

    if (distance > move->range) {
        printf("%s is out of range! (distance %d, range %d)\n",
               move->name, distance, move->range);

     snprintf(text, sizeof(text), "%s tried %s but was out of range",
     attacker->name, move->name);
     addToLog(log, text);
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

    if (defense == 0) {  //birazdan olabilecek sıfıra bölme hatasını önlemek için
        printf("Cannot calculate damage: defense is zero!\n");
        return;
    }

    double damage = move->power * (attack / defense) * typeEffect1 * typeEffect2 * stab;

    defender->currentHP -= (int)damage;

    snprintf(text, sizeof(text), "%s used %s (%d damage)", attacker->name, move->name, (int)damage);
    printf("%s\n", text);
    addToLog(log, text);
}

void switchToNextPokemon(Player *player, RoundLog *log) {  //pokemon bayıldıysa diğerine geçer
    char text[120];

    int current = player->currentIndex;

    snprintf(text, sizeof(text), "%s fainted", player->pokemons[current].name);
    printf("%s\n", text);
    addToLog(log, text);

    for (int i = 1; i <= 6; i++) {

        int nextIndex = (current + i) % 6;

        if (player->pokemons[nextIndex].currentHP > 0) {
            player->currentIndex = nextIndex;

            snprintf(text, sizeof(text), "%s is now active", player->pokemons[nextIndex].name);
            printf("%s\n", text);
            addToLog(log, text);

            return;
        }
    }
}


void applyDamage(Player *player1, Player *player2, int action1, int action2, int moveIndex1, int moveIndex2, RoundLog *log){
    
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

        if (pokemon1->speed >= pokemon2->speed) {  //hızı büyük olan önce saldırır
            performAttack(pokemon1, pokemon2, move1, player1->position, player2->position, log);

            if (pokemon2->currentHP > 0) {
            performAttack(pokemon2, pokemon1, move2, player2->position, player1->position, log);
        }
        }
        else {
             performAttack(pokemon2, pokemon1, move2, player2->position, player1->position, log);

            if (pokemon1->currentHP > 0) {
            performAttack(pokemon1, pokemon2, move1, player1->position, player2->position, log);
        }
    
        }

    }
    else if (action1 == 1) {
        performAttack(pokemon1, pokemon2, move1, player1->position, player2->position, log);
    }
    else if (action2 == 1) {
        performAttack(pokemon2, pokemon1, move2, player2->position, player1->position, log);
    }

    if (pokemon1->currentHP <= 0) {
    switchToNextPokemon(player1, log);
    }

    if (pokemon2->currentHP <= 0) {
    switchToNextPokemon(player2, log);
    }
}


int selectMove(Player *player) {  //saldırıyı seçiyor

    Pokemon *pokemon = &player->pokemons[player->currentIndex];

    printf("\nAvailable attacks for %s:\n", pokemon->name);

    for (int i = 0; i < 4; i++) {
        printf("%d. %s (Range: %d, Power: %.2lf)\n", i + 1,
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


int askPokemon(Player *player) {  //sadece sorar, uygulamaz
    int available = 0;
    for (int i = 0; i < 6; i++) {
        if (i != player->currentIndex && player->pokemons[i].currentHP > 0) {
            available = 1;
        }
    }
    if (!available) {
        printf("No other Pokemon available to switch!\n");
        return -1;
    }

    printf("\nAvailable Pokemons:\n");
    for (int i = 0; i < 6; i++) {
        if (player->pokemons[i].currentHP > 0) {
            printf("%d - %s (HP: %d/%d)\n", i + 1, player->pokemons[i].name,
                   player->pokemons[i].currentHP, player->pokemons[i].maxHP);
        }
    }

    int choice;
    printf("Please select a Pokemon to switch: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player->pokemons[choice - 1].currentHP <= 0 || choice - 1 == player->currentIndex) {
        printf("Invalid choice! Choose another Pokemon: ");
        scanf("%d", &choice);
    }
    return choice - 1;
}


Position askTarget(Player *player, Player *opponent) {  //sadece sorar ve doğrular (sınır, rakip hücresi, mesafe 1-3)
    int x, y;
    while (1) {
        printf("Please enter target x and y: ");
        scanf("%d %d", &x, &y);
        Position p = {x, y};

        if (x < 0 || x > 9 || y < 0 || y > 9) {
            printf("Invalid position! Coordinates must be between 0 and 9.\n");
        }
        else if (x == opponent->position.x && y == opponent->position.y) {
            printf("You cannot move to the opponent's cell!\n");
        }
        else {
            int d = calculateDistance(player->position, p);
            if (d < 1 || d > 3) {
                printf("Invalid movement! Distance must be between 1 and 3.\n");
            } else {
                return p;
            }
        }
    }
}


void applySwitch(Player *player, int idx, RoundLog *log) {  //değişimi uygular
    char text[200];
    snprintf(text, sizeof(text), "%s switched from %s to %s", player->name,
             player->pokemons[player->currentIndex].name, player->pokemons[idx].name);

    player->currentIndex = idx;
    printf("%s is now active!\n", player->pokemons[idx].name);
    addToLog(log, text);
}


void applyMove(Player *mover, Player *other, Position target, RoundLog *log) {  //hareketi uygular
    char text[120];

    if (target.x == other->position.x && target.y == other->position.y) {
        printf("Movement cancelled! The target cell is occupied.\n");
        snprintf(text, sizeof(text), "%s's movement was cancelled",
                 mover->pokemons[mover->currentIndex].name);
    } else {
        mover->position = target;
        snprintf(text, sizeof(text), "%s moved to (%d,%d)",
                 mover->pokemons[mover->currentIndex].name, target.x, target.y);
    }
    addToLog(log, text);
}


void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber) {  //bir round oynatır
    log->roundNumber = roundNumber;
    log->summary[0] = '\0';

    printBoard(*player1, *player2, roundNumber);

    int action1, action2;

    printf("\nPlayer 1, choose your action:\n1 - Attack\n2 - Change Pokemon\n3 - Move\n");
    scanf("%d", &action1);
    while (action1 < 1 || action1 > 3) {
        printf("Invalid choice! Please choose 1, 2 or 3: ");
        scanf("%d", &action1);
    }

    printf("\nPlayer 2, choose your action:\n1 - Attack\n2 - Change Pokemon\n3 - Move\n");
    scanf("%d", &action2);
    while (action2 < 1 || action2 > 3) {
        printf("Invalid choice! Please choose 1, 2 or 3: ");
        scanf("%d", &action2);
    }

    int moveIndex1 = -1, moveIndex2 = -1, newIdx1 = -1, newIdx2 = -1;
    Position target1 = player1->position;
    Position target2 = player2->position;

    printf("\nPlayer 1:\n");
    if (action1 == 1) moveIndex1 = selectMove(player1);
    else if (action1 == 2) newIdx1 = askPokemon(player1);
    else target1 = askTarget(player1, player2);

    printf("\nPlayer 2:\n");
    if (action2 == 1) moveIndex2 = selectMove(player2);
    else if (action2 == 2) newIdx2 = askPokemon(player2);
    else target2 = askTarget(player2, player1);
    
    if (newIdx1 >= 0) applySwitch(player1, newIdx1, log);  //değişimler
    if (newIdx2 >= 0) applySwitch(player2, newIdx2, log);

    //hareketler
    int p1First = player1->pokemons[player1->currentIndex].speed >= player2->pokemons[player2->currentIndex].speed;
    if (p1First) {
        if (action1 == 3) applyMove(player1, player2, target1, log);
        if (action2 == 3) applyMove(player2, player1, target2, log);
    } else {
        if (action2 == 3) applyMove(player2, player1, target2, log);
        if (action1 == 3) applyMove(player1, player2, target1, log);
    }
    
    applyDamage(player1, player2, action1, action2, moveIndex1, moveIndex2, log);  //saldırılar
}