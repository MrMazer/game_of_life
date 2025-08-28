#define _DEFAULT_SOURCE
#include <ncurses.h>
#include <stdio.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

void game_of_life();
void print_field(int field[HEIGHT][WIDTH], int day);
void update_field(
    int field[HEIGHT][WIDTH],
    int new_field[HEIGHT][WIDTH]);  // мб подразбить на проверку соседей для клеток под и обновление поля
void change_speed(char speed, int* speed_milisec);
void get_initial_configuration(int field[HEIGHT][WIDTH]);
int sum_neighbours(int index_h, int index_w, int field[HEIGHT][WIDTH]);
int predict_new_generation(int sum_neighbours, int is_alive);
int check_field(int field[HEIGHT][WIDTH]);
void copy_field(int field[HEIGHT][WIDTH], int new_field[HEIGHT][WIDTH]);
int sum_peoples(int field[HEIGHT][WIDTH]);
void count_day(int* day);
void init_ncurses();

int main() {
    game_of_life();
    return 0;
}

void game_of_life() {
    int field[HEIGHT][WIDTH];
    int field_next[HEIGHT][WIDTH];

    get_initial_configuration(field);

    init_ncurses();

    int exit_status = 0;
    int day = 0;
    int speed_milisec = 500;

    while (exit_status == 0) {
        char input_button;
        clear();
        print_field(field, day);
        update_field(field, field_next);
        copy_field(field_next, field);
        input_button = getch();
        change_speed(input_button, &speed_milisec);
        usleep(speed_milisec * 1000);
        count_day(&day);
        if (input_button == 'q' || input_button == 'Q' || check_field(field) == 1) exit_status = 1;
    }

    endwin();
}

void init_ncurses() {
    if (freopen("/dev/tty", "r", stdin)) initscr();  // ининциализация нкурсес
    nodelay(stdscr, true);                           // без задержки
    noecho();                                        // не показывать вводимый симво
    curs_set(FALSE);                                 // не показывать курсор
}

// vivod polya
void print_field(int field[HEIGHT][WIDTH], int day) {
    for (int index_h = 0; index_h < HEIGHT; ++index_h) {
        for (int index_w = 0; index_w < WIDTH; ++index_w) {
            if (field[index_h][index_w] == 0)
                mvprintw(index_h, index_w, " ");
            else if (field[index_h][index_w] == 1) {
                mvprintw(index_h, index_w, "#");
            }
        }
    }
    mvprintw(26, 0, "Alive: %d", sum_peoples(field));
    mvprintw(27, 0, "Day: %d", day);
}

// vvod na4al'noi konfiguracii
void get_initial_configuration(int field[HEIGHT][WIDTH]) {
    for (int index_h = 0; index_h < HEIGHT; ++index_h) {
        for (int index_w = 0; index_w < WIDTH; ++index_w) {
            scanf("%d", &field[index_h][index_w]);
        }
    }
}

int sum_neighbours(int index_h, int index_w, int field[HEIGHT][WIDTH]) {
    int sum = 0;  // summa
    // koordinati sosednih kletok
    int neighbour_index_h_up = index_h + 1;
    int neighbour_index_h_down = index_h - 1;
    int neighbour_index_w_right = index_w + 1;
    int neighbour_index_w_left = index_w - 1;
    // proverka kraev
    if (neighbour_index_h_down < 0) neighbour_index_h_down += HEIGHT;
    if (neighbour_index_h_up == HEIGHT) neighbour_index_h_up -= HEIGHT;
    if (neighbour_index_w_left < 0) neighbour_index_w_left += WIDTH;
    if (neighbour_index_w_right == WIDTH) neighbour_index_w_right -= WIDTH;

    // сумма всех соседей
    sum += field[neighbour_index_h_up][index_w];
    sum += field[neighbour_index_h_up][neighbour_index_w_right];
    sum += field[index_h][neighbour_index_w_right];
    sum += field[neighbour_index_h_down][neighbour_index_w_right];
    sum += field[neighbour_index_h_down][index_w];
    sum += field[neighbour_index_h_down][neighbour_index_w_left];
    sum += field[index_h][neighbour_index_w_left];
    sum += field[neighbour_index_h_up][neighbour_index_w_left];

    return sum;
}
// новое поколение живет/ не живет
int predict_new_generation(int sum_neighbours, int is_alive) {
    int prediction = -1;

    if ((sum_neighbours == 2 || sum_neighbours == 3) && is_alive == 1) {
        prediction = 1;
    } else if (sum_neighbours == 3 && is_alive == 0) {
        prediction = 1;
    } else {
        prediction = 0;
    }
    return prediction;
}
// смена скорости
void change_speed(char speed, int* speed_milisec) {
    if (speed == '1')
        *speed_milisec = 500;
    else if (speed == '2')
        *speed_milisec = 250;
    else if (speed == '3')
        *speed_milisec = 100;
    else if (speed == '4')
        *speed_milisec = 50;
    else if (speed == '5')
        *speed_milisec = 10;
}
// проверка поля
int check_field(int field[HEIGHT][WIDTH]) {
    int result = 0;
    if (sum_peoples(field) == 0 || sum_peoples(field) == 2000) {
        result = 1;
    }
    return result;
}

void update_field(int field[HEIGHT][WIDTH], int new_field[HEIGHT][WIDTH]) {
    for (int index_h = 0; index_h < HEIGHT; index_h++) {
        for (int index_w = 0; index_w < WIDTH; index_w++) {
            int sum_of_point = sum_neighbours(index_h, index_w, field);
            new_field[index_h][index_w] = predict_new_generation(sum_of_point, field[index_h][index_w]);
        }
    }
}

void copy_field(int field[HEIGHT][WIDTH], int new_field[HEIGHT][WIDTH]) {
    for (int index_h = 0; index_h < HEIGHT; ++index_h) {
        for (int index_w = 0; index_w < WIDTH; ++index_w) {
            new_field[index_h][index_w] = field[index_h][index_w];
        }
    }
}

int sum_peoples(int field[HEIGHT][WIDTH]) {
    int sum = 0;
    for (int index_h = 0; index_h < HEIGHT; ++index_h) {
        for (int index_w = 0; index_w < WIDTH; ++index_w) {
            sum += field[index_h][index_w];
        }
    }
    return sum;
}

void count_day(int* day) { (*day)++; }
