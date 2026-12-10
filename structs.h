typedef struct TypeEffect {

    char atkName[11];
    char defName[11];
    double multiplier;

} TypeEffect;

typedef struct Type {

    char name[11];
    TypeEffect effects[19];

} Type;

 typedef enum{

        Special,
        Physical

    } MoveCategory;

typedef struct Move {

    char name[50]; 
    Type type;
    MoveCategory category;
    double power;
    int range;

} Move;

typedef struct Position {

    int x;
    int y;

} Position;

typedef struct Pokemon {

    char name[50];
    Type types[2];
    int maxHP, currentHP;
    int attack, defense;
    int spAtk, spDef;
    int speed;
    Move moves[4];

} Pokemon;

typedef struct Player {

    char name[50];
    Pokemon pokemons[6];
    int currentIndex;
    Position position;

} Player;

typedef struct RoundLog {

    int roundNumber;
    char summary[200];

} RoundLog;