/*
	developer Vatsal Jagani
	Game 2048...
	language : C
		without using graphics..

	Runs on Windows, Linux and macOS terminals.
	Build:  gcc -std=c99 -O2 -o 2048 2048.c
	Play:   ./2048            (add --skip-intro to go straight to the game)
*/

#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif

#define SIZE 4
#define WIN_TILE 2048
#define MAX_MOVES 2048

/* keys returned by read_key() */
#define KEY_NONE 0
#define KEY_UP 1
#define KEY_DOWN 2
#define KEY_LEFT 3
#define KEY_RIGHT 4
#define KEY_QUIT 5

#ifdef _WIN32
#define BORDER "\xDB"          /* full block in the Windows console code page */
#define PR "\x02"              /* smiley in the Windows console code page */
#else
#define BORDER "\xE2\x96\x88"  /* full block, UTF-8 */
#define PR "\xE2\x98\xBB"      /* smiley, UTF-8 */
#endif

int Matrix[SIZE][SIZE] = {{0}};
int score = MAX_MOVES;   /* moves left */
static int skip_intro = 0;

void starting(void);
void wait_short(void);
void waitL(void);
void vname(void);
void printer(const char s[]);
void Display(void);
void print_ever(void);
void Action(int key);
void Random_creator(void);
void Starting_Random(void);
int Temp_counter(void);
int can_move(void);
void ending(void);
int Down(void);
int Up(void);
int Left(void);
int Right(void);


/* ---------- console helpers (Windows and POSIX) ---------- */

static void sleep_ms(int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

static void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

#ifndef _WIN32
static struct termios saved_terminal;
static int terminal_is_raw = 0;

static void restore_terminal(void)
{
    if (terminal_is_raw) {
        tcsetattr(STDIN_FILENO, TCSANOW, &saved_terminal);
        terminal_is_raw = 0;
    }
}

/* read keys one at a time without Enter, and don't echo them */
static void enable_raw_terminal(void)
{
    struct termios raw;
    if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO, &saved_terminal) != 0)
        return;
    raw = saved_terminal;
    raw.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0) {
        terminal_is_raw = 1;
        atexit(restore_terminal);
    }
}

/* true if another byte arrives within ms (used to tell Esc from arrow keys) */
static int input_waiting(int ms)
{
    fd_set fds;
    struct timeval tv;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    tv.tv_sec = 0;
    tv.tv_usec = ms * 1000;
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}
#endif

static int read_char(void)
{
#ifdef _WIN32
    return _getch();
#else
    /* read() rather than getchar(): stdio would buffer the rest of an arrow key */
    unsigned char c;
    return read(STDIN_FILENO, &c, 1) == 1 ? c : EOF;
#endif
}

/* wait for any key; ends the game if input is closed */
static void wait_key(void)
{
    if (read_char() == EOF) {
        exit(0);
    }
}

/* arrow keys or W A S D move, Esc or Q quits */
static int read_key(void)
{
    int c = read_char();
    switch (c) {
        case EOF: case 'q': case 'Q': return KEY_QUIT;
        case 'w': case 'W': return KEY_UP;
        case 's': case 'S': return KEY_DOWN;
        case 'a': case 'A': return KEY_LEFT;
        case 'd': case 'D': return KEY_RIGHT;
    }
#ifdef _WIN32
    if (c == 0 || c == 224) {
        switch (_getch()) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
        }
        return KEY_NONE;
    }
    if (c == 27)
        return KEY_QUIT;
#else
    if (c == 27) {
        if (!input_waiting(50))
            return KEY_QUIT;          /* Esc on its own */
        c = read_char();
        if (c == '[' || c == 'O') {   /* arrow key: Esc [ A, B, C or D */
            switch (read_char()) {
                case 'A': return KEY_UP;
                case 'B': return KEY_DOWN;
                case 'C': return KEY_RIGHT;
                case 'D': return KEY_LEFT;
            }
        }
        return KEY_NONE;
    }
#endif
    return KEY_NONE;
}


/* ---------- intro ---------- */

void starting(void)
{
    int i;
    char s1[]="WEL - COME";
    char s2[]="PRESS ANY KEY TO CONTINUE";
    char s3[]="THIS GAME IS DENOTED TO MY DEAR SISTER";
    char s4[]="                               SHRUTI";
    char s5[]="WEL-COME TO MY FIRST GAME IN 'C' 2048";

    char t[]="THANKS";
    char t1[]="Thanks to GOD for giving me proper inspiration.....";
    char t2[]="Thanks to my PARENTS whom wonderful bless always with me.....";
    char t3[]="Special thanks to Mr. Haresh Karena";


    waitL();
    waitL();

    printf("\n\n\n\n\n\n\n\t\t\t\t");
    printer(s1);
    waitL();
    waitL();
    printf("\n\n\n\n\n\n\n\n\t\t\t\t\t\t");
    printer(s2);
    wait_key();

    vname();

    printf("\n\n\n\n\t");
    printer(s5);
    waitL();
    printf("\n\n\n\n\t\t");
    waitL();
    printer(s3);
    printf("\n\n\t");
    printer(s4);
    waitL();
    waitL();
    waitL();
    waitL();
    waitL();
    waitL();
    clear_screen();

    printf("\n\n\t\t\t\t\t");
    printer(t);
    waitL();
    printf("\n\n\n\n\t");
    printer(t1);
    printf("\n\n\t");
    printer(t2);
    printf("\n\n\t");
    printer(t3);
    printf("\n\n\t");
    for(i=0;i<10;i++)
    {
        waitL();
    }
    clear_screen();
    printf("\n\n\n\t\t\tINSTRUCTION\n\n\n");
    printf(" ->  Enter arrow key to move\n\n");
    printf(" ->  For wining this game any one box have value 2048\n\n");
    printf(" -> You have maximum 2048 try to win the game\n\n");
    printf(" ->  Press Esc or Q to quit\n\n\n\n");
    printf("\t\t\t\t\t\tPRESS ANY KEY TO PLAY\n");
    wait_key();
}

void wait_short(void)
{
    if (!skip_intro)
        sleep_ms(10);
}

void waitL(void)
{
    int i;
    for(i=0;i<25;i++)
    {
        wait_short();
    }
}

void vname(void)
{
    clear_screen();
    printf("\n\n\n\n\n\n   %s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();
    printf("\n");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();
    printf("\n");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();
    printf("\n");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();
    printf("\n");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();
    printf("\n");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf(" ");wait_short();printf(" ");wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s",PR);wait_short();printf("%s\n\n",PR);wait_short();
    
    wait_key();
    waitL();
    printf("\n\t\t\t\t\t\tWAIT ");
}

void printer(const char s[])
{
    int i=0;
    while(s[i]!='\0')
    {
        putchar(s[i]);
        wait_short();
        wait_short();
        i++;
    }
}


/* ---------- game ---------- */

void Action(int key)
{
    int moved;

    switch(key)
    {
        case KEY_UP:    moved = Up();    break;
        case KEY_DOWN:  moved = Down();  break;
        case KEY_LEFT:  moved = Left();  break;
        case KEY_RIGHT: moved = Right(); break;
        default:
            return;     /* DO NOTHING */
    }
    if (!moved)
        return;         /* nothing slid: not a move */
    score--;
    Random_creator();
    Display();
}

/* put a 2 (or sometimes a 4) in a random empty box */
void Random_creator(void)
{
    int empty[SIZE * SIZE];
    int count = 0, i, j, pick;

    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            if (Matrix[i][j] == 0)
                empty[count++] = i * SIZE + j;
    if (count == 0)
        return;
    pick = empty[rand() % count];
    Matrix[pick / SIZE][pick % SIZE] = (rand() % 10 == 0) ? 4 : 2;
}

static void print_border_row(void)
{
    int i;
    printf("\t\t\t ");
    for (i = 0; i < 26; i++)
        printf("%s", BORDER);
    printf("\n");
}

void Display(void)
{
    /*  DONT DISPLAY 0
        CONSIDER 0 AS SINGLE SPACE
        DISPLAY
    */
    int i,j;
    clear_screen();
    print_ever();
    for(i=0;i<SIZE;i++)
    {
        printf("\t\t\t %s",BORDER);
        for(j=0;j<SIZE;j++)
        {
            if(Matrix[i][j]==0)
            {
                printf("      ");
            }
            else
                printf(" %4d ",Matrix[i][j]);
        }
        printf("%s\n\t\t\t %s                        %s\n",BORDER,BORDER,BORDER);
    }
    print_border_row();
    printf("\n");
}

void print_ever(void)
{
    printf("\n\n\n\t\t\tTWO-ZERO-FOUR-EIGHT\n");
    printf("\t\t\t\t\t\t\t\t SCORE  : %d\n\n\n\n",score);
    print_border_row();
}

void ending(void)
{
    printf("\n\n\t\t\t\tYOUR SCORE is  : %d\n",score);
}

void Starting_Random(void)
{
    memset(Matrix, 0, sizeof(Matrix));
    Random_creator();
    Random_creator();
    Display();
}

/* 1 = won, 0 = game over (no move left), -99 = keep playing */
int Temp_counter(void)
{
    int i,j;

    for(i=0;i<SIZE;i++)
        for(j=0;j<SIZE;j++)
            if(Matrix[i][j]>=WIN_TILE)
                return(1);
    if (can_move())
        return(-99);
    return(0);
}

/* any empty box, or two equal boxes side by side */
int can_move(void)
{
    int i,j;
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            if(Matrix[i][j]==0)
                return 1;
            if(j+1<SIZE && Matrix[i][j]==Matrix[i][j+1])
                return 1;
            if(i+1<SIZE && Matrix[i][j]==Matrix[i+1][j])
                return 1;
        }
    }
    return 0;
}

/*
   Slide one row or column. cell[0] is the box next to the wall it moves toward.
   Each box merges at most once per move, like the original 2048.
   Returns 1 if anything changed.
*/
static int slide_line(int *cell[SIZE])
{
    int values[SIZE], out[SIZE] = {0};
    int n = 0, k = 0, i, changed = 0;

    for (i = 0; i < SIZE; i++)
        if (*cell[i] != 0)
            values[n++] = *cell[i];
    for (i = 0; i < n; i++) {
        if (i + 1 < n && values[i] == values[i + 1]) {
            out[k++] = values[i] * 2;
            i++;
        } else {
            out[k++] = values[i];
        }
    }
    for (i = 0; i < SIZE; i++) {
        if (*cell[i] != out[i])
            changed = 1;
        *cell[i] = out[i];
    }
    return changed;
}

int Down(void)
{
    int i,j,changed=0;
    int *line[SIZE];
    for(j=0;j<SIZE;j++)
    {
        for(i=0;i<SIZE;i++)
            line[i]=&Matrix[SIZE-1-i][j];
        changed|=slide_line(line);
    }
    return changed;
}

int Up(void)
{
    int i,j,changed=0;
    int *line[SIZE];
    for(j=0;j<SIZE;j++)
    {
        for(i=0;i<SIZE;i++)
            line[i]=&Matrix[i][j];
        changed|=slide_line(line);
    }
    return changed;
}

int Right(void)
{
    int i,j,changed=0;
    int *line[SIZE];
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
            line[j]=&Matrix[i][SIZE-1-j];
        changed|=slide_line(line);
    }
    return changed;
}

int Left(void)
{
    int i,j,changed=0;
    int *line[SIZE];
    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
            line[j]=&Matrix[i][j];
        changed|=slide_line(line);
    }
    return changed;
}


#ifndef GAME2048_NO_MAIN
int main(int argc, char *argv[])
{
    int key, temp, i;
    unsigned int seed = (unsigned int)time(NULL);
    char s[]="THANKS TO PLAY AND GOOD LUCK FOR NEXT TIME ";

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--skip-intro") == 0)
            skip_intro = 1;
        else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc)
            seed = (unsigned int)strtoul(argv[++i], NULL, 10);
        else {
            printf("Usage: %s [--skip-intro] [--seed N]\n", argv[0]);
            return 2;
        }
    }

    setvbuf(stdout, NULL, _IONBF, 0);   /* show the typing effect letter by letter */
#ifdef _WIN32
    system("color F");
#else
    enable_raw_terminal();
#endif
    srand(seed);

    if (!skip_intro)
        starting();
    Starting_Random();
    while(1)
    {
        key = read_key();
        if (key == KEY_QUIT)   /* HERE IF USER WANT TO EXIT THEN PRESS ESC KEY */
            break;
        Action(key);
        temp=Temp_counter();
        if(temp==1)
        {
            printf("\n\t\t\tYOU WON");
            ending();
            break;
        }
        if(temp==0 || score<=0)
        {
            printf("\n\t\t\tSORRY !  GAME OVER\n");
            break;
        }
    }

    clear_screen();
    printf("\n\n\n\t");
    printer(s);
    printf("\n");
    waitL();
    waitL();
    waitL();
    waitL();
    return 0;
}
#endif
