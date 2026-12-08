//С
#define _CRT_SECURE_NO_WARNINGS    

#include <stdio.h>


void CreateBIN(char* fname)
{
    FILE* fout = fopen(fname, "wb");        // відкрили файл для запису
    if (fout == NULL)
    {
        printf("Cannot open file %s\n", fname);
        return;
    }

    char ch;                                
    double x;                               
    do
    {
        printf("enter number: "); scanf("%lf", &x);     
        fwrite(&x, sizeof(x), 1, fout);                
        printf("continue? (y/n): "); scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    printf("\n");

    fclose(fout);                           // закрили файл
}

void PrintBIN(char* fname)
{
    FILE* fin = fopen(fname, "rb");        
    if (fin == NULL)
    {
        printf("Cannot open file %s\n", fname);
        return;
    }

    double x;                               
    while (fread(&x, sizeof(x), 1, fin))    
    {
        printf("%g\n", x);                  
    }
    printf("\n");

    fclose(fin);                          
}

void WriteSumsOfNegativesBIN(char* fname, char* gname)
{
    FILE* f = fopen(fname, "rb");           
    if (f == NULL)
    {
        printf("Cannot open file %s\n", fname);
        return;
    }

    FILE* g = fopen(gname, "wb");           
    if (g == NULL)
    {
        printf("Cannot open file %s\n", gname);
        fclose(f);
        return;
    }

    double x;                               
    double sum = 0;                         
    while (fread(&x, sizeof(x), 1, f))     
    {
        if (x < 0)                          
        {
            sum += x;                       
            fwrite(&sum, sizeof(sum), 1, g);    
        }
    }

    fclose(f);                              
    fclose(g);
}

int main()
{
    // binary files
    char fname[100];                        // ім'я першого файлу
    printf("enter file name 1: "); scanf("%99s", fname);

    CreateBIN(fname);                      
    PrintBIN(fname);                       

    char gname[100];                        // ім'я другого файлу
    printf("enter file name 2: "); scanf("%99s", gname);

    WriteSumsOfNegativesBIN(fname, gname);  
    PrintBIN(gname);                        

    return 0;
}
