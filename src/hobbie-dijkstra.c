// Source - https://stackoverflow.com/a/42094467
// Posted by Lundin, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-09, License - CC BY-SA 4.0

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

#define MAP_SIZE 12

struct cell
{
    int weight; //the cost of this particular cell
    int distance; //the cumulative cost of this cell and the cells on the path to it
    struct  cell* previous;
    int x, y;
};typedef struct cell cell_t;

void arr_alloc (int size_x, int size_y, cell_t (**aptr)[size_x][size_y])
{
    *aptr = malloc( sizeof(cell_t[size_x][size_y]) ); // allocate a true 2D array
    assert(*aptr != NULL);
}

void arr_fill (int x, int y, cell_t array[x][y])
{
    for(int i=0; i<y; i++)
    {
        for(int j=0; j<x; j++)
        {
            array[j][i].weight = rand() % 9;
            array[j][i].distance = -1;
            array[j][i].x = j;
            array[j][i].y = i;
            array[j][i].previous = NULL;
        }
    }
}

void weight_print (int size_x, int size_y, cell_t array[size_x][size_y])
{
    for(int y = size_y-1; y >= 0; y--)
    {
        if (y < 10)
            printf(" ");
        printf("y%d| ", y);

        for(int x=0; x<size_x; x++)
        {
            if (array[x][y].distance < 10)
                printf(" ");
            if (array[x][y].distance == -1)
                printf(". ");
            else
                printf("%d ", array[x][y].distance);
        }
        printf("    ");

        for(int x=0; x<size_x; x++)
        {
            if (abs(array[x][y].weight) < 10)
                printf(" ");

            printf("%d ", array[x][y].weight);
        }

        printf("\n");
    }

    printf("     --------------------------------------\n     x0 x1 x2 x3 x4 x5 x6 x7 x8 x9 10 11 12\n\n");
}

void add_cell_to_explored(int explored[], int* explored_size, int x, int y)
{
    //printf("adding cell (%d, %d) = |%d| to explored, n. %d \n", x, y, x + 1000 * y,  *explored_size);
    explored[*explored_size] = x + 1000 * y;
    (*explored_size)++;
}

int is_cell_explored(const int explored[], const int* explored_size, int x, int y)
{
    //printf("searching for (%d, %d) = |%d| in explored... \n > ", x, y, x + 1000 * y);
    int r = 0;
    for (int i = 0; i < *explored_size; i++)
    {
        //printf("|%d|, ", explored[i]);
        if (explored[i] == x + 1000 * y)
            r = 1;
    }
    //if (r == 0)
        //printf("not explored.");

    return r;
}

int smaller_than_m1inf (int a, int b) //equivalent to the "smaller than" operator, except that -1 is treated as infinity.
{
    if (a == -1)
    {
        return 0;
    }
    if (b == -1)
    {
        return 1;
    }
    return a < b;
}

int is_inside(int x, int y, int loc_x, int loc_y)
{
    return loc_x > -1 && loc_y > -1 && loc_x < x && loc_y < y;
}

void find_shortest_distance (int size_x, int size_y, cell_t array[size_x][size_y], int explored[], int* const explored_size, int* shortest_x, int* shortest_y)
{

    int shortest = -1; //set the shortest path to inf
    //for each cell in the map
    for(int y=0; y<size_y; y++)
    {
        for(int x=0; x<size_x; x++)
        {
            if (!is_cell_explored(explored, explored_size,x , y) && //if this cell is not explored,
                smaller_than_m1inf(array[x][y].distance, shortest)) //and the distance to this cell is shorter than the current shortest found,
            {
                shortest = array[x][y].distance; //this is now the shortest distance we've found
                //write down the location of the cell with the shortest distance
                *shortest_x = x;
                *shortest_y = y;
            }
        }
    }
}

int main (void)
{
    //x and y are the dimensions of the grid map
    int size_x = MAP_SIZE;
    int size_y = MAP_SIZE;
    cell_t (*map)[size_x][size_y]; //2D array of cells. Each cell contains a weight and a distance
    arr_alloc(size_x, size_y, &map); //creates the 2D array

    arr_fill(size_x,size_y,*map); //fills the array with random weights

    //user defines the start & end coordinates
    int start_x, start_y, end_x, end_y;
    printf("please select start coords \n");
    scanf(" %d %d", &start_x, &start_y); //I could check whether they're out of bounds, but idc
    (*map)[start_x][start_y].distance = 0;
    (*map)[start_x][start_y].weight = 99;
    printf("please select end coords \n");
    scanf(" %d %d", &end_x, &end_y);
    (*map)[start_x][start_y].weight = 0;

    //1D array carrying a list of all the cells that have already been explored
    int explored_cells[size_x * size_y];
    int explored_cells_size = 0; //number of cells which have been explored so far

    //closest cell is the cell whose neighbor we check. It is the unexplored cell with the shortest distance.
    int closest_x, closest_y;

    weight_print(size_x,size_y,*map);
    //for loop runs until the end cell has been explored or x * y loops have been performed (this is to avoid infinite loops if it bugs out).
    for (int k=0; k < size_x*size_y && !is_cell_explored(explored_cells, &explored_cells_size, end_x, end_y); k++)
    {
        //pick new Closest cell
        find_shortest_distance(size_x,size_y,*map, explored_cells, &explored_cells_size, &closest_x, &closest_y);
        printf("pick new Closest cell (%d , %d)\n", closest_x, closest_y);


        printf("add Closest (%d , %d) to explored \n", closest_x, closest_y);
        //add Closest to explored_cells
        add_cell_to_explored(explored_cells, &explored_cells_size, closest_x, closest_y);

        //for each tile neighboring Closest
        //5printf("neighbors:");
        for (int y = -1; y <= 1; y++)
        {
            for (int x = -1; x <= 1; x++)
            {

                //for each neighbor, if it has not been explored yet
                if (is_inside(size_x,size_y,closest_x + x,closest_y + y) && !is_cell_explored(explored_cells, &explored_cells_size, closest_x + x, closest_y + y))
                {
                    printf("  (%d , %d) \n", closest_x + x, closest_y + y);

                    /*printf("closest.dist is (%d, %d) %d,"
                           " neighbor.dist is (%d, %d) %d,"
                           " neighbor.weight is %d, \n",
                           closest_x, closest_y, (*map)[closest_x][closest_y].distance,
                           closest_x + i, closest_y + j, (*map)[closest_x + i][closest_y + j].distance,
                           (*map)[closest_x + i][closest_y + j].weight);*/

                    printf("overwriting distance: min(%d, %d) \n", (*map)[closest_x][closest_y].distance + (*map)[closest_x + x][closest_y + y].weight, (*map)[closest_x + x][closest_y + y].distance);

                    //if the neighbor's currently recorded distance is longer than it would be by pathing thru Closest,
                    if (smaller_than_m1inf((*map)[closest_x][closest_y].distance + (*map)[closest_x + x][closest_y + y].weight
                                                                               , (*map)[closest_x + x][closest_y + y].distance))
                    {
                        //update the neighbor's distance
                        (*map)[closest_x + x][closest_y + y].distance =
                          (*map)[closest_x][closest_y].distance + (*map)[closest_x + x][closest_y + y].weight;
                        //write down Closest as the neighbor's previous
                        (*map)[closest_x + x][closest_y + y].previous = &(*map)[closest_x][closest_y];
                    }
                }
            }
        }
        weight_print(size_x,size_y,*map);
        //printf("distance print \n");
        //distance_print(x,y, *map);
    }
    printf("free map \n");

    cell_t path = (*map)[end_x][end_y];
    while (path.previous != NULL)
    {
        printf("(%d , %d) from \n", path.x, path.y);
        path = *path.previous;
    }
    printf("(%d , %d)\n", path.x, path.y);


    free(map); // free the whole 2D array
    return 0;
}