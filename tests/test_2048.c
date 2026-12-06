/* Unit tests for the game logic in 2048.c.  Run: make test */
#define GAME2048_NO_MAIN
#include "../2048.c"

static int failures = 0;

/* keep the keyboard helpers referenced so -Wall stays quiet; main() isn't built here */
void (*keep_enable_raw_terminal)(void) = enable_raw_terminal;
int (*keep_read_key)(void) = read_key;

#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } else { printf("PASS: %s\n", msg); } } while (0)

static void set_board(int b[SIZE][SIZE]) { memcpy(Matrix, b, sizeof(Matrix)); }
static int board_is(int b[SIZE][SIZE]) { return memcmp(Matrix, b, sizeof(Matrix)) == 0; }
static void set_row(const int r[SIZE]) { memset(Matrix, 0, sizeof(Matrix)); memcpy(Matrix[0], r, sizeof(Matrix[0])); }
static int row_is(const int r[SIZE]) { return memcmp(Matrix[0], r, sizeof(Matrix[0])) == 0; }

int main(void)
{
    {
        int in[SIZE] = {2, 2, 2, 2}, want[SIZE] = {4, 4, 0, 0};
        set_row(in); CHECK(Left() == 1 && row_is(want), "2 2 2 2 left -> 4 4");
    }
    {
        int in[SIZE] = {2, 2, 4, 0}, want[SIZE] = {4, 4, 0, 0};
        set_row(in); CHECK(Left() == 1 && row_is(want), "2 2 4 left -> 4 4 (a new 4 doesn't merge again)");
    }
    {
        int in[SIZE] = {4, 0, 4, 8}, want[SIZE] = {8, 8, 0, 0};
        set_row(in); CHECK(Left() == 1 && row_is(want), "4 _ 4 8 left -> 8 8");
    }
    {
        int in[SIZE] = {0, 0, 0, 2}, want[SIZE] = {2, 0, 0, 0};
        set_row(in); CHECK(Left() == 1 && row_is(want), "_ _ _ 2 left -> 2");
    }
    {
        int in[SIZE] = {2, 4, 8, 16};
        set_row(in); CHECK(Left() == 0 && row_is(in), "2 4 8 16 left doesn't move");
    }
    {
        int in[SIZE] = {2, 2, 2, 0}, want[SIZE] = {0, 0, 2, 4};
        set_row(in); CHECK(Right() == 1 && row_is(want), "2 2 2 _ right -> _ _ 2 4");
    }
    {
        int in[SIZE][SIZE] = {{2,0,0,0},{2,0,0,0},{4,0,0,0},{4,0,0,0}};
        int up[SIZE][SIZE] = {{4,0,0,0},{8,0,0,0},{0,0,0,0},{0,0,0,0}};
        int down[SIZE][SIZE] = {{0,0,0,0},{0,0,0,0},{4,0,0,0},{8,0,0,0}};
        set_board(in); CHECK(Up() == 1 && board_is(up), "column up -> 4 8");
        set_board(in); CHECK(Down() == 1 && board_is(down), "column down -> 4 8 at the bottom");
    }
    {
        int full[SIZE][SIZE] = {{2,4,2,4},{4,2,4,2},{2,4,2,4},{4,2,4,2}};
        set_board(full);
        CHECK(can_move() == 0 && Temp_counter() == 0, "full board with no pairs is game over");
        Random_creator();
        CHECK(board_is(full), "no new box on a full board");
        full[3][3] = 4;
        set_board(full);
        CHECK(can_move() == 1 && Temp_counter() == -99, "a pair left means keep playing");
    }
    {
        int won[SIZE][SIZE] = {{2048,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
        set_board(won); CHECK(Temp_counter() == 1, "2048 box wins");
    }
    {
        int i, j, n, ok = 1;
        srand(1);
        for (n = 0; n < 200; n++) {
            int count = 0, before = 0;
            memset(Matrix, 0, sizeof(Matrix));
            Matrix[n % SIZE][(n / SIZE) % SIZE] = 8;
            for (i = 0; i < SIZE; i++) for (j = 0; j < SIZE; j++) before += Matrix[i][j] != 0;
            Random_creator();
            for (i = 0; i < SIZE; i++) for (j = 0; j < SIZE; j++) {
                if (Matrix[i][j] != 0) count++;
                if (Matrix[i][j] != 0 && Matrix[i][j] != 2 && Matrix[i][j] != 4 && Matrix[i][j] != 8) ok = 0;
            }
            if (count != before + 1 || Matrix[n % SIZE][(n / SIZE) % SIZE] != 8) ok = 0;
        }
        CHECK(ok, "new box is a 2 or 4 in an empty spot");
    }

    printf("%d failed\n", failures);
    return failures != 0;
}
