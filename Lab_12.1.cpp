// Лабораторна робота № 12.1 Бінарні файли

#include <iostream>
#include <fstream>

using namespace std;

void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);          //відкрили файл для запису
    if (!fout)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    char ch;                                   
    double x;                                   
    do
    {
        cout << "enter number: "; cin >> x;     
        fout.write((char*)&x, sizeof(x));       
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

// Виведення вмісту файлу чисел на екран
void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);           
    if (!fin)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    double x;                                   
    while (fin.read((char*)&x, sizeof(x)))      
    {
        cout << x << endl;                     
    }
    cout << endl;
}

void WriteSumsOfNegativesBIN(char* fname, char* gname)
{
    ifstream f(fname, ios::binary);             
    ofstream g(gname, ios::binary);             
    if (!f || !g)
    {
        cout << "Cannot open file" << endl;
        return;
    }

    double x;                                   
    double sum = 0;                             
    while (f.read((char*)&x, sizeof(x)))        
    {
        if (x < 0)                              
        {
            sum += x;                          
            g.write((char*)&sum, sizeof(sum)); 
        }
    }
}

int main()
{
    char fname[100];                            
    cout << "enter file name 1: "; cin >> fname;

    CreateBIN(fname);                          
    PrintBIN(fname);                           

    char gname[100];                            
    cout << "enter file name 2: "; cin >> gname;

    WriteSumsOfNegativesBIN(fname, gname);                 
    PrintBIN(gname);                            

    return 0;
}
