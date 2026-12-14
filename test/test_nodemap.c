//
// Created by pastry on 2026-12-02.
//
#include "mtest.h"
#include "nodemap.h"
#include "cost.h"
#include "Dijkstra_pathfinding.h"

TEST_CASE(test_name_here,
    /* Arrange */
    /* Act */
    /* Assert */
)

TEST_CASE(testNeighbors,
    /* Arrange */
      int cols;
      int rows;
      int count;
      FILE *textfile=fopen("input.txt","r");
      if(textfile==NULL) {
          printf("Error opening file");
          exit(EXIT_FAILURE);
      }
      int cellSize;
      Cell** grid =readFile(textfile,&cellSize,&rows,&cols);

      int **neighbors;
      int row=0;
      int col=0;
    /* Act */
    neighbors=getNeighbours(grid,row,col,rows,cols, &count);
    /* Assert */
    assert(neighbors[1][0]==1 && neighbors[1][1]==1);
)

MAIN_RUN_TESTS(testNeighbors);
