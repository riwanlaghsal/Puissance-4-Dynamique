// ldd: -lncurses
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#define MIN_WIDTH 4
#define MAX_WIDTH 26
#define MIN_HEIGHT 4
#define MAX_HEIGHT 16
#define MIN_PLAYERS 2
#define MAX_PLAYERS 8
#define DEFAULT_WIDTH 16
#define DEFAULT_HEIGHT 16
#define DEFAULT_PLAYERS 2

int width;
int height;
int players;

char **board;
char CHIP[MAX_PLAYERS] = "XOABCDEFG";

void INIT_SCREEN (void) {
  initscr();
  raw();
  keypad(stdscr, TRUE);
  noecho();
}

void DONE_SCREEN (void) {
  endwin();
  exit(0);
}

void read_args(int argc, char *argv[]) {
  
    if (argc > 1) {
      width = atoi(argv[1]);
    }
    if (argc > 2) {
      height = atoi(argv[2]);
    }
    if (argc > 3) {
      players = atoi(argv[3]);
    }
  
  if (width < MIN_WIDTH || width > MAX_WIDTH) {
    width = getenv("P4WIDTH") ? atoi(getenv("P4WIDTH")) : DEFAULT_WIDTH;
  }
  
  if (height < MIN_HEIGHT || height > MAX_HEIGHT) {
    height = getenv("P4HEIGHT") ? atoi(getenv("P4HEIGHT")) : DEFAULT_HEIGHT;
  }

  if (players < MIN_PLAYERS || players > MAX_PLAYERS) {
    players = getenv("P4PLAYERS") ? atoi(getenv("P4PLAYERS")) : DEFAULT_PLAYERS;
  }
}

void init_board(void)
{
  board = malloc(height * sizeof(char *));
  for (int i = 0; i < height; i++) {
    board[i] = malloc(width * sizeof(char));
    for (int j = 0; j < width; j++) {
      board[i][j] = ' ';
    }
  }
}

void draw_board(void) {
  clear();
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printw("|%c", board[i][j]);
    }
    printw("|\n");
    }
  for (int j = 0; j < width; j++) {
    printw("+-");
  }
  printw("+\n");

  for (int j = 0; j < width; j++) {
    printw(" %c", 'A' + j);
  }
  printw("\n");
  refresh();
}

int get_col (void) {
  int key;
  int index = 0;
  
  while(1) {
  	key = getch();
    
  	if (key == KEY_BACKSPACE) {
      return -1;
  	}
  
  	else if (key >= 'A' && key <= 'A' + width) {
      return key - 'A'; 
  	}
  
  	else if (key >= 'a' && key <= 'a' + width) {
      return key - 'a'; 
  	}
  }
}

int add_coin (int col, int player) {
  for (int row = height - 1; row >= 0; row--) {
    if (board[row][col] == ' ')
    {
      board[row][col] = CHIP[player];
      return (player + 1) % players;
    }
  }
  return player;
}

int game_over(void) {
  int full = 1;
  
  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      if (board[row][col] == ' ') {
        full = 0;
        break;
      }
    }
    if (!full) {
      break;
    }
  }
  
  if (full) {
    return 1;
  }
  
  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      
      if (board[row][col] == ' ') {
        continue;
      }
      
      if (col < width - 4 &&
          board[row][col] == board[row][col + 1] &&
          board[row][col] == board[row][col + 2] &&
          board[row][col] == board[row][col + 3]) {
        return board[row][col];
      }
      
      if (col < width - 4 &&
          board[row][col] == board[row + 1][col] &&
          board[row][col] == board[row + 2][col] &&
          board[row][col] == board[row + 3][col]) {
        return board[row][col];
      }
      
      if (col < width - 4 &&
          board[row][col] == board[row + 1][col + 1] &&
          board[row][col] == board[row + 2][col + 2] &&
          board[row][col] == board[row + 3][col + 3]) {
        return board[row][col];
      }
      if (col < width - 4 &&
          board[row][col] == board[row + 1][col - 1] &&
          board[row][col] == board[row + 2][col - 2] &&
          board[row][col] == board[row + 3][col - 3])
      {
        return board[row][col];
      }
    }
  }
  return 0;
}

void play(void) {
  int current_player = 0;
  int status;
  
  while (1) {
    status = game_over();
    if (status != 0) {
      break;
    }
    clear();
    draw_board();
    printw("C'est au tour du joueur %c\n", CHIP[current_player]);
    refresh();
    int col = get_col();
    int result = add_coin(col, current_player);
    
    if (result == current_player) {
      printw("Colonne pleine, réessayez !\n");
      refresh();
    }
    current_player = result;
    clear();
  	draw_board();
  }
 
  
  if (status == 1) {
    printw("Match Nul ! La grille est pleine\n");
    refresh();
  }
  else {
    printw("Le joueur %i a gagné\n", current_player);
    refresh();
  }   
}

int main (int argc, char *argv[]) {
  read_args(argc, argv);
  INIT_SCREEN();
  init_board();
  draw_board();
  get_col();
  play();
  getch();
  DONE_SCREEN();
}
