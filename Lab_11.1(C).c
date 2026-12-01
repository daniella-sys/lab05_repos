#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

//С

void PrintTXT(char* fname)         
{
    FILE* f;                       
    int ch;                        

    if ((f = fopen(fname, "r")) == NULL)    
    {
        printf("File is not opened!\n");
        return;
    }
    while ((ch = fgetc(f)) != EOF)  
        putchar(ch);                
    printf("\n");
    fclose(f);                      
}


int FindFourthDotFromEnd(char* fname, int* i, int* j)
{
    FILE* f;                       
    int ch;                        
    int li[4], lj[4];              
    int k = 0;                     
    int line = 1;                   
    int pos = 0;                  

    if ((f = fopen(fname, "r")) == NULL)    
        return 0;

    while ((ch = fgetc(f)) != EOF)  
    {
        if (ch == '\n')             
        {
            line++;                 
            pos = 0;
        }
        else
        {
            pos++;                  
            if (ch == '.')
            {
                li[k % 4] = line;   
                lj[k % 4] = pos;    
                k++;                
            }
        }
    }
    fclose(f);                   

    if (k < 4)                    
        return 0;

    *i = li[k % 4];               
    *j = lj[k % 4];          
    return 1;
}

int main()
{
   
    char fname[100];                
    int i, j;

    printf("enter file name: ");
    scanf("%99s", fname);

    PrintTXT(fname);                

    if (FindFourthDotFromEnd(fname, &i, &j))
        printf("i = %d, j = %d\n", i, j);
    else
        printf("The 4th dot from the end is not found "
            "(file is not opened or fewer than four dots)\n");

    return 0;
}
