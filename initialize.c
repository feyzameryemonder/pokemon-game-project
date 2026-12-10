#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "structs.h"

void initializeTypes(Type types[]){

    FILE *file = fopen("types.txt", "r");
    if (file == NULL){
        printf("Error: types.txt could not be opened!\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++){
        if (fscanf(file, "%s", types[i].name) != 1) {
            printf("Error: Could not read type name!\n");
            fclose(file);
            exit(1);
        }

        for (int j = 0; j < 18; j++){  //o türün karşısındaki 18 savunma türü ve çarpanını okur
            if (fscanf(file, "%s %lf", types[i].effects[j].defName, &types[i].effects[j].multiplier) != 2) {
                printf("Error: Could not read type effect!\n");
                fclose(file);
                exit(1);
            
            }
            strcpy(types[i].effects[j].atkName, types[i].name);
        }
        
        strcpy(types[i].effects[18].atkName, types[i].name);
        strcpy(types[i].effects[18].defName, "None");  
        types[i].effects[18].multiplier = 1.0;
    }
    fclose(file);
}

void initializeMoves(Move **moves, int *moveCount, Type types[]){

    FILE *file = fopen("moves.txt", "r");
    if (file == NULL){
        printf("Error: moves.txt could not be opened!\n");
        exit(1);
    }
    
    *moveCount = 0;  //satır sayısını buluyoruz(moveCount)
    int ch;
    int lastCh = 0;
    while ((ch = fgetc(file)) != EOF) {
        lastCh = ch;
        if (ch == '\n') {
            (*moveCount)++;
        }
    }
    
    if (lastCh != '\n' && lastCh != 0) {  //son satır boş olmayabilir
        (*moveCount)++;
    }
    
    *moves = (Move *)malloc((*moveCount) * sizeof(Move));  //dinamik bellek ayırma
    if (*moves == NULL){
        printf("Error: Memory allocation failed for moves!\n");
        fclose(file);
        exit(1);
    }
     
    rewind(file); //dosyayı başa sar

    char typeName[20];
    char categoryStr[20];
    double powerValue;

    int i=0;
    for (i = 0; i < *moveCount; i++){
        
        if (fscanf(file, "%s %s %s %lf",
           (*moves)[i].name, typeName, categoryStr, &powerValue) != 4) {  //verilen sıralama name type category power
           printf("Error: Could not read move!\n");
           fclose(file);
           exit(1);
       }

        (*moves)[i].power = powerValue;

        if (strcmp(categoryStr, "Physical") == 0){  //kategoriye göre range
            (*moves)[i].category = Physical;
            (*moves)[i].range = 2;
        }
        else if (strcmp(categoryStr, "Special") == 0) {
            (*moves)[i].category = Special;
            (*moves)[i].range = 4;
        }
        else {
            printf("Error: Invalid move category '%s'!\n", categoryStr);
            fclose(file);
            exit(1);
        }
        
        int typeFound = 0;
        for (int t = 0; t < 18; t++){
            if (strcmp(types[t].name, typeName) == 0){
                (*moves)[i].type = types[t];
                typeFound = 1;
                break;
            }
        }
        
        if (!typeFound) {
            printf("Error: Move type '%s' not found!\n", typeName);
            exit(1);
        }
    }
    fclose(file);
    }


void initializePokemons(Pokemon **pokemons, int *pokemonCount, Move moves[], int moveCount, Type types[]){
    
    FILE *file = fopen("pokemon.txt", "r");
    if (file == NULL){
        printf("Error: pokemon.txt could not be opened!\n");
        exit(1);
    }

    *pokemonCount = 0;  //satır sayısını buluyoruz(pokemonCount), move ile aynı mantık
    int ch;
    int lastCh = 0;
    while ((ch = fgetc(file)) != EOF){
        lastCh = ch;
        if (ch == '\n'){
            (*pokemonCount)++;
        }
    }
    if (lastCh != '\n' && lastCh != 0) {
        (*pokemonCount)++;
    }
    
    *pokemons = (Pokemon *)malloc((*pokemonCount) * sizeof(Pokemon));  
    if (*pokemons == NULL){
        printf("Error: Memory allocation failed for pokemons!\n");
        fclose(file);
        exit(1);
    }
    
    rewind(file);

    char name[50], type1Str[20], type2Str[20];
    int maxHP, attack, defense, spAtk, spDef, speed;
    
    for (int i = 0; i < *pokemonCount; i++){  
        if (fscanf(file, "%s %s %s %d %d %d %d %d %d",
               name, type1Str, type2Str, &maxHP, &attack, &defense, &spAtk, &spDef, &speed) != 9) {
            printf("Error: Could not read Pokemon!\n");
            fclose(file);
            exit(1);
        }

        strcpy((*pokemons)[i].name, name);
        (*pokemons)[i].maxHP = maxHP;
        (*pokemons)[i].currentHP = maxHP;
        (*pokemons)[i].attack = attack;
        (*pokemons)[i].defense = defense;
        (*pokemons)[i].spAtk = spAtk;
        (*pokemons)[i].spDef = spDef;
        (*pokemons)[i].speed = speed;

        
        int type1Found = 0;  //1.tür kontrolü
        for (int t = 0; t < 18; t++){
            if (strcmp(types[t].name, type1Str) == 0){
                (*pokemons)[i].types[0] = types[t];
                type1Found = 1;
                break;
            }
        }
        if (!type1Found) {
            printf("Error: Pokemon type '%s' not found!\n", type1Str);
            exit(1);
        }
        
        if (strcmp(type2Str, "-") == 0) {  //2.tür kontrolü, yoksa none
            strcpy((*pokemons)[i].types[1].name, "None");
            for (int k = 0; k < 18; k++) {
                (*pokemons)[i].types[1].effects[k].multiplier = 1.0;
            }
        } else {
            int type2Found = 0;
            for (int t = 0; t < 18; t++) {
                if (strcmp(types[t].name, type2Str) == 0) {
                    (*pokemons)[i].types[1] = types[t];
                    type2Found = 1;
                    break;
                }
            }
            if (!type2Found) {
                printf("Error: Pokemon secondary type '%s' not found!\n", type2Str);
                exit(1);
            }
        }
        
        if (moveCount < 4) {  //birazdan oluşabilecek sonsuz döngüyü engellemek için kontrol
            printf("Error: moveCount is less than 4! Cannot assign 4 unique moves.\n");
            exit(1);
        }

        int selectedMoves[4] = {-1, -1, -1, -1};  //benzersiz 4 hamle bulma
        for (int m = 0; m < 4; m++){
            int randomMoveIndex;
            int isDuplicate;

            do{
                isDuplicate = 0;
                randomMoveIndex = rand() % moveCount; 
                
                for (int prev = 0; prev < m; prev++){   
                    if (selectedMoves[prev] == randomMoveIndex){
                        isDuplicate = 1;
                        break;
                    }
                }
            } while (isDuplicate); 

            selectedMoves[m] = randomMoveIndex;
            (*pokemons)[i].moves[m] = moves[randomMoveIndex];
            
        }
    }
    
    fclose(file);
}


void initialize(Player *player1, Player *player2, Move **moves, int *moveCount,
     Pokemon **pokemons, int *pokemonCount, Type types[]) {

    srand(time(NULL));
    initializeTypes(types);
    initializeMoves(moves, moveCount, types);
    initializePokemons(pokemons, pokemonCount, *moves, *moveCount, types);

    if (*pokemonCount < 6) {
    printf("Error: Not enough Pokemons!\n");
    exit(1);
    }
    
    strcpy(player1->name, "Player 1");
    strcpy(player2->name, "Player 2");
    
    player1->currentIndex = 1;
    player2->currentIndex = 1;
    
    player1->position.x = 0;
    player1->position.y = 4;

    player2->position.x = 9;
    player2->position.y = 4;

    //player 1 için rastgele ve benzersiz 6 pokemon seçimi
    int selectedIndicesP1[6] = {-1, -1, -1, -1, -1, -1};
    for (int i = 0; i < 6; i++) {
        int randIdx;
        int isDuplicate;
        do {
            isDuplicate = 0;
            randIdx = rand() % (*pokemonCount);
            for (int j = 0; j < i; j++) {
                if (selectedIndicesP1[j] == randIdx) {
                    isDuplicate = 1;
                    break;
                }
            }
        } while (isDuplicate);
        selectedIndicesP1[i] = randIdx;
        player1->pokemons[i] = (*pokemons)[randIdx];
    }

    //player 2 için
    int selectedIndicesP2[6] = {-1, -1, -1, -1, -1, -1};
    for (int i = 0; i < 6; i++) {
        int randIdx;
        int isDuplicate;
        do {
            isDuplicate = 0;
            randIdx = rand() % (*pokemonCount);
            
            for (int j = 0; j < i; j++) {
                if (selectedIndicesP2[j] == randIdx) {
                    isDuplicate = 1;
                    break;
                }
            }
        } while (isDuplicate);
        selectedIndicesP2[i] = randIdx;
        player2->pokemons[i] = (*pokemons)[randIdx];
    }
}