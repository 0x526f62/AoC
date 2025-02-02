// this program will read a file from the provided commandline argument into a
// buffer for processing the buffer will be in an arena.

// https://adventofcode.com/2015/day/3
#include <corecrt.h>
#include <stdbool.h>
#include <stdio.h>

#define NOB_IMPLEMENTATION
#include <nob.h>
#define ARENA_IMPLEMENTATION
#include <arena.h>

enum compassdirection { N, E, W, S };

typedef struct house house;
struct house {
  size_t id;
  struct house* N;
  struct house* E;
  struct house* W;
  struct house* S;
  int x;
  int y;
  int presentcount;
};

typedef struct myfile {
  FILE *fp;
  size_t seekcount;
} myfile;

// Checks if the provided command-line arguments are valid and attempts to open
// the specified file. Parameters:
//   fp - A pointer to a myfile struct to store the file pointer and seek count.
//   argc - A pointer to the number of command-line arguments.
//   argv - An array of command-line arguments.
// Returns:
//   true if the file is successfully opened, false otherwise.
bool filecheck(myfile *fp, int const *argc, char const *argv[]) {
  if (*argc != 2) {
    printf("This program requires one argument. Usage: %s <filename>\n",
           argv[0]);
    return false;
  }
  fp->fp = fopen(argv[1], "r");
  if (fp->fp == NULL) {
    printf("Failed to open file: %s\n", argv[1]);
    return false;
  }

  fseek(fp->fp, 0, SEEK_END);
  fp->seekcount = ftell(fp->fp);
  fseek(fp->fp, 0, SEEK_SET);
  return true;
}

// establish a default arena for the program.
Arena default_arena = {0};
Arena *context_arena = &default_arena;

void *context_alloc(size_t size) {
  assert(context_arena);
  return arena_alloc(context_arena, size);
}


int housesvisited = 0;
int emptyblocks = 1;
// confirms if the new block is an empty house
// Parameters:
//   h - A pointer to the house to check.
// Returns:
//   true if the house is empty, false otherwise.
// Effects:
//   emptyhouses counter incremented
bool emptyhouse(house *h) {
  if (h==NULL) {     
      printf(" Empty Block ");
    return true;
  }
  printf(" Occupied Block ");
  return false;
}


/**
 * Creates a new house in the specified direction from the current house.
 *
 * Parameters:
 *   currentHouse - The current house from which to create a new house.
 *   direction - The direction in which to create the new house (N, E, S, or W).
 *
 * Returns:
 *   A pointer to the newly created house, or NULL if the current house is NULL
 * or the direction is invalid.
 */
house *newhouse(house *currentHouse, enum compassdirection direction) {
  if (currentHouse == NULL) {
    return NULL;
  }
  house *newHouse = context_alloc(sizeof(house));
  newHouse->id = 0;
  newHouse->x = 0;
  newHouse->y = 0;
  newHouse->presentcount = 0;
  newHouse->N = NULL;
  newHouse->E = NULL;
  newHouse->W = NULL;
  newHouse->S = NULL;
  emptyblocks++;

  switch (direction) {
  case N:
    currentHouse->S = newHouse;
    newHouse->N = currentHouse;
    newHouse->id = currentHouse->id + 1000000000;
    newHouse->x = currentHouse->x;
    newHouse->y = currentHouse->y - 1;
    break;
  case E:
    currentHouse->W = newHouse;
    newHouse->E = currentHouse;
    newHouse->id = currentHouse->id + 1000000;
    newHouse->x = currentHouse->x - 1;
    newHouse->y = currentHouse->y;
    break;
  case S:
    currentHouse->N = newHouse;
    newHouse->S = currentHouse;
    newHouse->id = currentHouse->id + 1;
    newHouse->x = currentHouse->x;
    newHouse->y = currentHouse->y + 1;
    break;
  case W:
    currentHouse->E = newHouse;
    newHouse->W = currentHouse;
    newHouse->id = currentHouse->id + 1000;
    newHouse->x = currentHouse->x + 1;
    newHouse->y = currentHouse->y;
    break;
  default:
    return NULL;
  }

  return newHouse;
}





int main(int argc, char const *argv[]) {
    //printf("Arena size: %d\n", context_arena->begin.size); 
  myfile fp = {0};
  // create the starting house
  house* startpoint = context_alloc(sizeof(house));
  startpoint->id = 0;
  startpoint->x = 0;
  startpoint->y = 0;
  startpoint->presentcount = 0;
  startpoint->N = NULL;
  startpoint->E = NULL;
  startpoint->W = NULL;
  startpoint->S = NULL;
  emptyblocks++;

  if (filecheck(&fp, &argc, argv)) {
    printf("Opened %s  of length %llu \n ", argv[1], fp.seekcount);
    char* buffer = context_alloc(fp.seekcount + 1);
    assert(fp.fp);
    fgets(buffer, fp.seekcount, fp.fp);

    
    house* currenthouse = startpoint;
    currenthouse->presentcount++;
    printf("Starting at house id:%zd   at x:%d  y:%d  delivered:%d \n",
        currenthouse->id, currenthouse->x, currenthouse->y,
        currenthouse->presentcount);
    
    for (int i = 0; i < fp.seekcount; i++) {
      printf("\n Moving %c ", buffer[i]);
      switch (buffer[i]) {
      case '^':
        if (emptyhouse(currenthouse->N)) {
          currenthouse = newhouse(currenthouse, S);
        }
        else { currenthouse = currenthouse->N; }
        currenthouse->presentcount++;
        break;
      case '>':
        if (emptyhouse(currenthouse->E)) {
          currenthouse = newhouse(currenthouse, W);
        }
        else {
            currenthouse = currenthouse->E;
        }
        currenthouse->presentcount++;
        break;
      case '<':
        if (emptyhouse(currenthouse->W)) {
          currenthouse = newhouse(currenthouse, E);
        }
        else {
            currenthouse = currenthouse->W;
        }
        currenthouse->presentcount++;
        break;
      case 'v':
        if (emptyhouse(currenthouse->S)) {
          currenthouse = newhouse(currenthouse, N);
        }
        else {
            currenthouse = currenthouse->S;
        }
        currenthouse->presentcount++;
        break;
      default:
        printf("\n\n What you talk'n about, Willis?\n\n");
        break;
      }

      printf(" at house id:%zd   at x:%d  y:%d  delivered:%d \n",
             currenthouse->id, currenthouse->x, currenthouse->y,
             currenthouse->presentcount);
    }

  } else {
    printf("Failed to open file: %s\n", argv[1]);
    return 1;
  }
  printf("Total houses visited: %d\n", emptyblocks);
  return 0;
}
