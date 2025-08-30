#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct node {

    int cell_value, number;
    char property[30];
    struct node * next;

};

struct node * new_node(int value, int nr, char prop[]){

    struct node * nou = NULL;
    nou = (struct node *) malloc(sizeof(struct node));

    strcpy(nou -> property, prop);
    nou -> cell_value = value;
    nou -> number = nr;
    nou -> next = NULL;

    return nou;

}

struct node * insert(struct node *head ,int value, int nr, char prop[]){

    struct node * ptr = head, *nou = NULL;
    nou = new_node(value, nr, prop);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr -> next;

    ptr -> next = nou;

    return head;

}

// -------------DISPLAY-----------

void display_all(struct node * head){

    struct node * ptr = head;

    while(ptr){

        printf("%d %s", ptr -> cell_value, ptr -> property);
        if(strcmp( ptr -> property, "dubleaza") == 0)  printf("\n");
        else printf(" %d\n", ptr -> number);

        ptr = ptr -> next;
    }

}

// ------------OTHER_FUNCTIONS------

int get_next_cell(struct node * head, int current, int dies){

    int cell = current + dies, is_going = 1;
    struct node * ptr = head;

    while(is_going){
            
        is_going = 0;
        while(ptr){

            if(ptr -> cell_value == cell){

                is_going = 1;
                if(strcmp(ptr -> property, "avanseaza") == 0) cell += ptr -> number;
                else if( strcmp(ptr -> property, "intoarce") == 0 ) cell -= ptr -> number;
                else cell += dies; // nu stiu excat daca mai merge inca o data valoarea zarului sau merge inca de 2 ori valoarea zarului

            }

            ptr = ptr -> next;
        }

    }

    return cell;
}







int main(){

int command, nr_cells, nr_special_cells,c,r;
char prop[30];
struct node* cells = NULL;

printf("Input: ");
scanf("%d%d", &nr_cells,&nr_special_cells);

 for(int i = 0; i < nr_special_cells; i++){

    scanf("%d%s", &c, prop);
    //printf("%d %s ", c, prop);
    if(strcmp(prop,"dubleaza") != 0) {
        scanf("%d", &r);
        cells = insert(cells, c, r, prop);
        //printf("%d\n", r);
    }
    else cells = insert(cells, c, 0, prop);

}

scanf("%d", &command);

switch (command)
{
case 1:{

    display_all(cells);

    break;
}   

case 2:{

    int current_cell, dies_number, next_cell;
    scanf("%d%d", &current_cell, &dies_number);

     next_cell = get_next_cell(cells, current_cell, dies_number);

     printf("%d", next_cell);

    break;
}

case 3:{

    int jucator1 = 0, jucator2 = 0, count =1, dies_number;

    while( scanf("%d", &dies_number) != EOF ){

        if(count % 2 == 1) jucator1 = get_next_cell(cells, jucator1, dies_number);
        else jucator2 = get_next_cell(cells, jucator2, dies_number);

        if(jucator1 >= nr_cells){
            printf("1\n%d", jucator2);
            break;
        }
        else if(jucator2 >= nr_cells){
            printf("2\n%d", jucator1);
            break;
        }

        count ++;

    }


    break;
}

default:
    break;
}


}