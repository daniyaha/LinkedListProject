
/*
Name :Danya Ameed Masoud
ID : 1230197
Section: 2
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct TaskNode {
    int id;
    char name[50];
    char date[15];
    float duration;
} Task;
struct node{
 Task data;
struct node *link;
};
////////////////////////////////

//Stack Functions

typedef struct node2* PtrToNode;
typedef PtrToNode Stack;
struct node2{
     Task task;;
    PtrToNode Next;
};
//////////////////////////////////////
int IsEmpty( Stack S ){
    return S->Next == NULL;
}
Stack CreateStack( ){
    Stack S;
    S = malloc( sizeof( struct node2 ) );
    if( S == NULL )
        printf( "Out of space!" );
    S->Next = NULL;
    MakeEmpty( S );
    return S;
}
///////////////////////////////////
void MakeEmpty( Stack S ){
    if( S == NULL )
        printf( "Out of space!" );
    else
        while( !IsEmpty( S ))
            Pop( S );
}
//pop
void Pop( Stack S ){
    PtrToNode firstCell;
    if( IsEmpty( S ) )
        printf( "Empty stack" );
    else{
        firstCell = S->Next;
        S->Next = S->Next->Next;
        free( firstCell );
}
}
//top
int Top( Stack S ){
    if( !IsEmpty( S ) )
        return S->Next->task.id;
    printf( "Empty stack" );
    return 0;
}
//push
void Push( Task X, Stack S ){
    PtrToNode temp;
    temp = malloc( sizeof( struct node ) );
    if( temp == NULL)
        printf( "Out of space!" );
    else{
            temp->task = X;
            temp->Next = S->Next;
            S->Next = temp;
    }
}
//

////////////////////////////////////////////////////////////////
//is Empty
int isEmpty(struct node* L){
    return L->link== NULL;

}
////////////////////////////////
//Find element in a linkedList
int isInList(struct node *head,int x){
    struct node* ptr = head->link;
    while (ptr!=NULL ){

        if(ptr->data.id == x)
            return 1;
        ptr = ptr->link;

    }
    return 0;


}
//////////////////////////////////////////////
//Count the number of nodes
void countt(struct node *head){
    int count =0;
    struct node* ptr = NULL; //Here it Counts the header as a node
    ptr = head;
    if(ptr->link==NULL)
        printf("Empty");

    while(ptr != NULL){
        count++;
        ptr = ptr->link;
    }
   printf("Count = %d\n", count);
}
//////////////////////////////////////
//Checks if this is the last node
int isLast(struct node* L,struct node* p){
    return p->link == NULL;


}
///////////////////////////////////////////
//find the previous of an element
struct node* FindPrevious(int X, struct node* L){
struct node* P;
P = L;
while(P->link != NULL && P->link->data.id != X)
P = P->link;
return P;
}
//////////////////////////////////////////////////////////

//Delete  x in LikedList

void Delete(int id, struct node* L){
struct node* P, *temp;
if(!isInList(L,id)){
    printf("Not in List\n");
    return;

}



P = FindPrevious(id, L);
if( !isLast(P, L) ){
temp = P->link;
P->link = temp->link;
free(temp);

}
}
////////////////////////////////
//DeleteFirst
struct node* deleteFirst(struct node* L){
    if(L->link == NULL)
        printf("List is already empty");
    else{
        struct node* ptr= L;
        L = L->link;
        free(ptr);
        ptr =NULL;

    }
    return L;


};
////////////////////////////////
//Inserting
void AddTask(struct node* L) {
    struct node* temp, *ptr;

    int idd;
    char namee[50], datee[15];
    float durationn;


    printf("Enter id: ");
    scanf("%d", &idd);

    ptr = L->link;
    while (ptr != NULL) {
        if (ptr->data.id == idd) {
            printf("A task with ID %d already exists. Please use a unique ID.\n", idd);
            return;
        }
        ptr = ptr->link;
    }


    temp = (struct node*)malloc(sizeof(struct node));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }


    temp->data.id = idd;

    printf("Enter Name: ");
    scanf("%s", namee);
    strcpy(temp->data.name, namee);

    printf("Enter Date: ");
    scanf("%s", datee);
    strcpy(temp->data.date, datee);

    printf("Enter Duration: ");
    scanf("%f", &durationn);
    temp->data.duration = durationn;

    temp->link = NULL;

    // Insert at the end
    ptr = L;
    while (ptr->link != NULL)
        ptr = ptr->link;

    ptr->link = temp;
    printf("Task added successfully.\n");
}

////////////////////////////////
//Printing the list
void PrintList(struct node* L){
struct node* P = L->link;
if( isEmpty(L))
printf("Empty list\n");

while(P!=NULL){

printf("%d,%s, %s,%.2f\n", P->data.id, P->data.name, P->data.date, P->data.duration);

P=P->link;
}

printf("\n");

}
////////////////////////////////
//DeleteTheList
void DeleteList(struct node* L){
    struct node* p,*temp;
    p = L->link;
    L->link = NULL;
    while(p!=NULL){
        temp = p->link;
        free(p);
        p = temp;


    }

}
////////////////////////////////
//Loading tasks from file into Linked List
////////////////////////////////
//Loading tasks from file into Linked List
struct node* LoadTasksFiles(struct node* head){

struct node* n1;
    FILE*in;

    in= fopen("tasks.txt","r");
    if (in == NULL) {
        printf("Can't Open file\n");
        return head;
    }
    char line[130];
    while (fgets(line, sizeof(line), in)) {
        struct node* newNode = (struct node*)malloc(sizeof(struct node));
        if (newNode == NULL) { //to check if we could not allocate memory
            printf("Memory allocation failed\n");
            fclose(in);
            return head;
        }

    //To seperate the information and add them to the new node
    char* token = strtok(line, "#");
        if (token != NULL)
            newNode->data.id = atoi(token);

        token = strtok(NULL, "#");
        if (token != NULL)
        strcpy(newNode->data.name, token);

        token = strtok(NULL, "#");
        if (token != NULL)
        strcpy(newNode->data.date, token);

        token = strtok(NULL, "#");
        if (token != NULL)
        newNode->data.duration = atof(token);

        newNode->link = NULL;

        // Add newNode to the linked list
        if (head == NULL) {
            head = newNode;
        } else {
            //inserting the new node
            struct node* temp = head;
            while (temp->link != NULL)
                temp = temp->link;
            temp->link = newNode;
        }
    }

    fclose(in);

    return head;
}
/////////////////////////////////////////////////////////////////////

void SearchForTaskID(struct node *head){
    printf("Enter the Id");
    int idS;
    scanf("%d", &idS);
    int found =0;
    struct node* ptr = head;
    while (ptr!=NULL ){

        if(ptr->data.id == idS){
                printf("%d,%s, %s,%.2f\n", ptr->data.id, ptr->data.name,ptr->data.date, ptr->data.duration);
                found =1;
                break;


        }



        ptr = ptr->link;


    }
     if(!found) printf("Not Found!");




}

void SearchForTaskName(struct node *head){
    printf("Enter the name");
    char  nameS [50] ;
    scanf("%s", nameS);
    int found =0;
    struct node* ptr = head;
    while (ptr!=NULL ){

        if(strcmp(ptr->data.name,nameS) == 0){
                printf("%d,%s, %s,%.2f\n", ptr->data.id, ptr->data.name,ptr->data.date, ptr->data.duration);
                found =1;
                break;


        }



        ptr = ptr->link;


    }
     if(!found) printf("Not Found!");


}
//I wanna create a linkedList for performed Tasks
void performed(int id, struct node *head,Stack S){

    struct node* ptr = head->link;
    struct node* taskToPerform = NULL;

    while (ptr != NULL) {
        if (ptr->data.id == id) {
            taskToPerform = ptr;  // Store the task to be added to the stack
            break;
        }
        ptr = ptr->link;
    }

    // If task is found, push it to the stack
    if (taskToPerform != NULL) {
        Push(taskToPerform->data, S);  // S is the stack

    } else {
        printf("Task with ID %d not found in the list.\n", id);




}
}

void undo(Stack S, Stack undoo, struct node* head) {
    if (IsEmpty(S)) {
        printf("No performed tasks to undo.\n");
        return;
    }


    Task lastTask = S->Next->task;

    Pop(S);

    // Push to undo stack
    Push(lastTask, undoo);

    // Add back to linked list at the end
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Memory allocation failed while undoing.\n");
        return;
    }

    newNode->data = lastTask;
    newNode->link = NULL;

    struct node* ptr = head;
    while (ptr->link != NULL)
        ptr = ptr->link;
    ptr->link = newNode;


}


void PrintUndoStack(Stack UndoStack) {
    PtrToNode temp = UndoStack->Next;

    while (temp != NULL) {
        printf("%d - %s\n", temp->task.id, temp->task.name);
        temp = temp->Next;
    }
}
void PrintStack(Stack S) {
    PtrToNode temp = S->Next;
    while (temp != NULL) {
        printf("%d , %s\n", temp->task.id, temp->task.name);
        temp = temp->Next;
    }
}
////////////////////////////////////////////////////////////////

void Report(struct node* head, Stack S, Stack undoo) {
    FILE* reportFile = fopen("Report.txt", "w");
    if (reportFile == NULL) {
        printf("Error");
        return;
    }


    fprintf(reportFile, "performed tasks\n");
    PtrToNode temp = S->Next;
    while (temp != NULL) {
        fprintf(reportFile, "%d,%s,%s,%.2f\n", temp->task.id, temp->task.name, temp->task.date, temp->task.duration);
        temp = temp->Next;
    }

    fprintf(reportFile, "Undone Tasks\n");
    temp = undoo->Next;
    while (temp != NULL) {
        fprintf(reportFile, "%d,%s,%s,%.2f\n",temp->task.id, temp->task.name, temp->task.date, temp->task.duration);
        temp = temp->Next;
    }


    fprintf(reportFile, "Unperformed Tasks\n");
    struct node* ptr = head->link;
    while (ptr != NULL) {
        int per = 0;
        PtrToNode tempp = S->Next;
        while (tempp != NULL) {
        if (tempp->task.id == ptr->data.id) {
          per = 1;
                break;
            }
            tempp = tempp->Next;
        }

        if (!per) {
            fprintf(reportFile, "%d,%s,%s,%.2f\n",ptr->data.id,ptr->data.name,ptr->data.date,ptr->data.duration);
        }
        ptr = ptr->link;
    }

    fclose(reportFile);
    printf("Report printed successfully\n");
}

int main()
{

    struct node* head = malloc(sizeof(struct node));
head->link = NULL;

    Stack S = CreateStack();
     Stack S2 = CreateStack();


    //head = (struct node *) malloc(sizeof(struct node)); // No nead 'm already doing this in the functions
    //head->link = NULL;

     int idDel;
    int op=0;

    while (op != 10){

        displayMainMenu();
        printf("Enter The operation You want to do\n");
        scanf("%d",&op);

        switch (op){
            case 1:
                head = LoadTasksFiles(head);
                //PrintList(head); -> For checking

                break;
            case 2:
                AddTask(head);
                //PrintList(head);
                break;
            case 3:

                printf("Enter the ID of the Task you want to delete:");
                scanf("%d",&idDel);
                Delete(idDel,head);
                // PrintList(head);

                break;
            case 4:
                printf("Enter 1 or 2 to search for Task by ID or Name\n 1.Search by ID\n 2.Search by Name");
                int search;
                scanf("%d",&search);
                if (search == 1)
                    SearchForTaskID(head);

                else if (search==2)
                    SearchForTaskName(head);

                else printf("Enter a valid Number");




                break;
            case 5:
                printf("Unperformed Tasks\n");
                 PrintList(head);


                break;
            case 6:
                //Perform a task , I want to add it to the stack and also delete it from the list
                printf("Enter the ID of the Task you have Performed:");

                int IDper;
                scanf("%d",&IDper);
                 performed(IDper,head,S);
                 //PrintStack(S); - checking
                Delete(IDper,head);
                // PrintList(head); - for checking


                break;
            case 7:

                undo(S, S2,head);

                //PrintUndoStack(S2);
                break;
            case 8:
                PrintStack(S);
                break;
            case 9:
                Report(head, S, S2);
                break;
            case 10:
                exit(0);
                break;
            default:
                printf("There is no such operation\n");
                break;
        }
    }

    return 0;

}
void displayMainMenu(){
    printf("Please Select an oporation (1-10)\n 1- Load Tasks File \n 2- Add a new Task \n 3- Delete a Task \n 4- Search for a Task\n 5- View Unperformed Tasks\n 6- Perform a Task\n 7- Undo Last Performed Task\n 8- View Performed Tasks\n 9- Generate Summary Report\n 10- Exit\n");


}
