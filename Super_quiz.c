/* super_quiz_final.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

#define QUESTIONS_PER_LEVEL 5
#define TIME_PER_QUESTION 15
#define SCORE_FILE "scores.txt"

typedef struct {
    char question[256];
    char options[4][128];
    char answer;
    char hint[128];
} Question;

/* GLOBALS */
char playerName[64];
int totalScore = 0;
int totalAnswered = 0;
int correctAnswers = 0;

int lifeline5050 = 1;
int lifelineSkip = 1;
int lifelineHint = 1;

HANDLE hConsole;

/* FUNCTION PROTOTYPES */
void welcome(void);
void clearInputBuffer(void);
void pauseScreen(void);
void setColor(int c);

void loadQuestions(Question easy[], int *eC,
                   Question medium[], int *mC,
                   Question hard[], int *hC);
void shuffle(Question arr[], int n);

int playLevel(Question arr[], int count, int requiredCorrect, int points);
int askQuestion(Question *q, int points);

char readAnswerWithTimeout(int sec, char *special);
void apply5050(Question *q, int visible[]);
void showLifelines(void);

void saveScore(void);

/* No beep functions — silent */
void playCorrectSound(void) { }
void playWrongSound(void) { }
void playTimeoutSound(void) { }

/* SET COLOR */
void setColor(int c) {
    SetConsoleTextAttribute(hConsole, c);
}

/* CLEAR INPUT */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* PAUSE */
void pauseScreen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

/* WELCOME */
void welcome(void) {
    system("cls");
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    setColor(14);
    printf("================================================\n");
    printf("                SUPER QUIZ GAME   \n");
    printf("================================================\n\n");
    setColor(7);

    while (1) {
        printf("Enter your name: ");
        if (scanf(" %[^\n]", playerName) == 1) {
            clearInputBuffer();
            if (strlen(playerName) > 0) break;
        }
    }

    system("cls");
    setColor(11);
    printf("Welcome, %s!\n", playerName);
    setColor(7);
    printf("Timer: %d sec | Lifelines: 50-50, Skip, Hint | Score saved\n\n", TIME_PER_QUESTION);

    printf("Press any key to start...");
    getch();
}

/* LOAD QUESTIONS — No repetition because separate arrays */
void loadQuestions(Question easy[], int *eC,
                   Question medium[], int *mC,
                   Question hard[], int *hC)
{
    int i;

    /* EASY */
    i = 0;
    strcpy(easy[i].question,"What is the capital of France?");
    strcpy(easy[i].options[0],"Berlin");
    strcpy(easy[i].options[1],"Madrid");
    strcpy(easy[i].options[2],"Paris");
    strcpy(easy[i].options[3],"Rome");
    strcpy(easy[i].hint,"City of Light");
    easy[i].answer='C'; i++;

    strcpy(easy[i].question,"Red + Blue = ?");
    strcpy(easy[i].options[0],"Green");
    strcpy(easy[i].options[1],"Purple");
    strcpy(easy[i].options[2],"Orange");
    strcpy(easy[i].options[3],"Brown");
    strcpy(easy[i].hint,"Think violet");
    easy[i].answer='B'; i++;

    strcpy(easy[i].question,"King of the Jungle?");
    strcpy(easy[i].options[0],"Tiger");
    strcpy(easy[i].options[1],"Lion");
    strcpy(easy[i].options[2],"Bear");
    strcpy(easy[i].options[3],"Elephant");
    strcpy(easy[i].hint,"Roars loud");
    easy[i].answer='B'; i++;

    strcpy(easy[i].question,"5 + 7 = ?");
    strcpy(easy[i].options[0],"10");
    strcpy(easy[i].options[1],"11");
    strcpy(easy[i].options[2],"12");
    strcpy(easy[i].options[3],"13");
    strcpy(easy[i].hint,"Twelve");
    easy[i].answer='C'; i++;

    strcpy(easy[i].question,"How many continents?");
    strcpy(easy[i].options[0],"5");
    strcpy(easy[i].options[1],"6");
    strcpy(easy[i].options[2],"7");
    strcpy(easy[i].options[3],"8");
    strcpy(easy[i].hint,"More than six");
    easy[i].answer='C'; i++;

    *eC = i;


    /* MEDIUM */
    i = 0;
    strcpy(medium[i].question,"Who wrote Romeo & Juliet?");
    strcpy(medium[i].options[0],"Dickens");
    strcpy(medium[i].options[1],"Shakespeare");
    strcpy(medium[i].options[2],"Twain");
    strcpy(medium[i].options[3],"Austen");
    strcpy(medium[i].hint,"English playwright");
    medium[i].answer='B'; i++;

    strcpy(medium[i].question,"Largest planet?");
    strcpy(medium[i].options[0],"Saturn");
    strcpy(medium[i].options[1],"Jupiter");
    strcpy(medium[i].options[2],"Uranus");
    strcpy(medium[i].options[3],"Neptune");
    strcpy(medium[i].hint,"Big red spot");
    medium[i].answer='B'; i++;

    strcpy(medium[i].question,"WW2 ended in?");
    strcpy(medium[i].options[0],"1943");
    strcpy(medium[i].options[1],"1944");
    strcpy(medium[i].options[2],"1945");
    strcpy(medium[i].options[3],"1946");
    strcpy(medium[i].hint,"Mid 40s");
    medium[i].answer='C'; i++;

    strcpy(medium[i].question,"Symbol for Gold?");
    strcpy(medium[i].options[0],"Go");
    strcpy(medium[i].options[1],"Gd");
    strcpy(medium[i].options[2],"Au");
    strcpy(medium[i].options[3],"Ag");
    strcpy(medium[i].hint,"Starts with A");
    medium[i].answer='C'; i++;

    strcpy(medium[i].question,"Bones in adult human body?");
    strcpy(medium[i].options[0],"186");
    strcpy(medium[i].options[1],"206");
    strcpy(medium[i].options[2],"226");
    strcpy(medium[i].options[3],"246");
    strcpy(medium[i].hint,"Around 200");
    medium[i].answer='B'; i++;

    *mC = i;


    /* HARD */
    i = 0;
    strcpy(hard[i].question,"What happens if you free() twice?");
    strcpy(hard[i].options[0],"Undefined behavior");
    strcpy(hard[i].options[1],"Safe");
    strcpy(hard[i].options[2],"More memory freed");
    strcpy(hard[i].options[3],"Compiler error");
    strcpy(hard[i].hint,"Dangerous");
    hard[i].answer='A'; i++;

    strcpy(hard[i].question,"Keyword preventing optimization?");
    strcpy(hard[i].options[0],"const");
    strcpy(hard[i].options[1],"volatile");
    strcpy(hard[i].options[2],"static");
    strcpy(hard[i].options[3],"register");
    strcpy(hard[i].hint,"Used for I/O");
    hard[i].answer='B'; i++;

    strcpy(hard[i].question,"Smallest prime?");
    strcpy(hard[i].options[0],"0");
    strcpy(hard[i].options[1],"1");
    strcpy(hard[i].options[2],"2");
    strcpy(hard[i].options[3],"3");
    strcpy(hard[i].hint,"Even prime");
    hard[i].answer='C'; i++;

    strcpy(hard[i].question,"Wright brothers first flight?");
    strcpy(hard[i].options[0],"1901");
    strcpy(hard[i].options[1],"1903");
    strcpy(hard[i].options[2],"1905");
    strcpy(hard[i].options[3],"1907");
    strcpy(hard[i].hint,"Early 1900s");
    hard[i].answer='B'; i++;

    strcpy(hard[i].question,"Hardest natural substance?");
    strcpy(hard[i].options[0],"Gold");
    strcpy(hard[i].options[1],"Iron");
    strcpy(hard[i].options[2],"Diamond");
    strcpy(hard[i].options[3],"Platinum");
    strcpy(hard[i].hint,"Very shiny");
    hard[i].answer='C'; i++;

    *hC = i;
}

/* SHUFFLE */
void shuffle(Question arr[], int n) {
    int i, j;
    Question temp;
    for (i=n-1; i>0; i--) {
        j = rand() % (i+1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

/* LIFELINES PRINT */
void showLifelines(void) {
    if (lifeline5050) setColor(10); else setColor(8);
    printf("50-50 ");

    if (lifelineSkip) setColor(10); else setColor(8);
    printf("Skip ");

    if (lifelineHint) setColor(10); else setColor(8);
    printf("Hint");

    setColor(7);
}

/* TIMER INPUT */
char readAnswerWithTimeout(int sec, char *special) {
    time_t start = time(NULL);
    int loops;
    char c;
    *special = '\0';

    while (1) {
        int elapsed = (int)(time(NULL) - start);
        if (elapsed >= sec) return '\0';

        printf("\rTime left: %2d sec  ", sec - elapsed);
        fflush(stdout);

        loops = 0;
        while (loops < 10) {
            if (kbhit()) {
                c = getch();
                c = toupper(c);
                printf("%c\n", c);
                if (c=='L' || c=='S' || c=='H') *special = c;
                return c;
            }
            Sleep(100);
            loops++;
        }
    }
}

/* 50-50 */
void apply5050(Question *q, int visible[]) {
    int correct = q->answer - 'A';
    int wrong[3];
    int wc=0, i;

    for (i=0;i<4;i++)
        if (i!=correct) wrong[wc++] = i;

    {
        int keep = wrong[rand()%wc];
        for (i=0;i<4;i++) visible[i]=0;
        visible[correct]=1;
        visible[keep]=1;
    }
}

/* ASK QUESTION */
int askQuestion(Question *q, int points) {
    int visible[4] = {1,1,1,1};
    char special;
    char ans;
    int i;

    while (1) {
        system("cls");
        setColor(11);
        printf("Player: %s   Score: %d   Correct: %d   Lifelines: ",
               playerName,totalScore,correctAnswers);
        showLifelines();
        setColor(7);

        printf("\n\n");
        setColor(14);
        printf("%s\n\n", q->question);
        setColor(7);

        for (i=0;i<4;i++){
            if (visible[i]) printf(" %c) %s\n", 'A'+i, q->options[i]);
            else printf(" %c) ----\n", 'A'+i);
        }

        printf("\n(L)=lifeline  (S)=skip  (H)=hint\nAnswer: ");

        ans = readAnswerWithTimeout(TIME_PER_QUESTION,&special);

        if (ans=='\0'){
            printf("\nTime's up!\n");
            playTimeoutSound();
            totalAnswered++;
            return 0;
        }

        /* LIFELINE */
        if (special=='L'){
            printf("\n1)50-50 %s   2)Skip %s   3)Hint %s\nChoose: ",
                lifeline5050?"(OK)":"(Used)",
                lifelineSkip?"(OK)":"(Used)",
                lifelineHint?"(OK)":"(Used)");
            ans = getche();
            printf("\n");

            if (ans=='1' && lifeline5050){
                lifeline5050=0;
                apply5050(q,visible);
                continue;
            }
            if (ans=='2' && lifelineSkip){
                lifelineSkip=0;
                printf("Skipped!\n");
                return 0;
            }
            if (ans=='3' && lifelineHint){
                lifelineHint=0;
                printf("Hint: %s\n",q->hint);
                Sleep(1000);
                continue;
            }
            continue;
        }

        /* SKIP */
        if (special=='S'){
            if (!lifelineSkip){ printf("Already used!\n"); Sleep(500); continue; }
            lifelineSkip=0;
            printf("Skipped!\n");
            return 0;
        }

        /* HINT */
        if (special=='H'){
            if (!lifelineHint){ printf("Already used!\n"); Sleep(500); continue; }
            lifelineHint=0;
            printf("Hint: %s\n",q->hint);
            Sleep(1000);
            continue;
        }

        /* NORMAL ANSWER */
        ans = toupper(ans);
        totalAnswered++;

        if (ans == q->answer) {
            printf("\nCorrect! +%d\n",points);
            playCorrectSound();
            correctAnswers++;
            totalScore+=points;
            Sleep(600);
            return points;
        }

        printf("\nWrong! Correct: %c\n",q->answer);
        playWrongSound();
        Sleep(600);
        return 0;
    }
}

/* LEVEL PLAY */
int playLevel(Question arr[], int count, int req, int points){
    int correct = 0;
    int i;

    shuffle(arr,count);

    for (i=0;i<QUESTIONS_PER_LEVEL;i++){
        if (askQuestion(&arr[i],points)>0)
            correct++;
    }

    printf("\nLevel result: %d/%d (need %d)\n",
           correct,QUESTIONS_PER_LEVEL,req);

    return (correct>=req);
}

/* SAVE SCORE — Clean format */
void saveScore(void){
    FILE *f = fopen(SCORE_FILE,"a");
    time_t t=time(NULL);
    char *dt = ctime(&t);
    float acc;

    if (!f) return;

    dt[strcspn(dt,"\n")] = '\0';

    acc = (totalAnswered>0) ? (100.0f*correctAnswers/totalAnswered) : 0;

    fprintf(f,"\n============================\n");
    fprintf(f,"Name: %s\n",playerName);
    fprintf(f,"Score: %d\n",totalScore);
    fprintf(f,"Correct: %d/%d\n",correctAnswers,totalAnswered);
    fprintf(f,"Accuracy: %.1f%%\n",acc);
    fprintf(f,"Date: %s\n",dt);
    fprintf(f,"============================\n");

    fclose(f);

    printf("\nScore saved!\n");
}

/* MAIN */
int main(){
    Question easy[10], medium[10], hard[10];
    int eC, mC, hC;

    srand((unsigned)time(NULL));
    welcome();

    loadQuestions(easy,&eC, medium,&mC, hard,&hC);

    system("cls");
    setColor(11); printf("==== LEVEL 1: EASY ====\n"); setColor(7);
    if (!playLevel(easy,eC,3,1)){ saveScore(); pauseScreen(); return 0;}

    setColor(10); printf("\nLevel Up ? MEDIUM\n"); setColor(7); Sleep(600);
    if (!playLevel(medium,mC,3,2)){ saveScore(); pauseScreen(); return 0;}

    setColor(14); printf("\nLevel Up ? HARD\n"); setColor(7); Sleep(600);
    if (!playLevel(hard,hC,4,3)){ saveScore(); pauseScreen(); return 0;}

    printf("\n?? CONGRATULATIONS! ALL LEVELS CLEARED!\n");
    saveScore();
    pauseScreen();
    return 0;
}

