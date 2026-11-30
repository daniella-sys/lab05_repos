#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

//С++

void PrintTXT(char* fname)          
{
    ifstream fin(fname);            // відкрили файл для зчитування
    if (!fin)                       // перевірка, чи вдалося відкрити файл
    {
        cout << "File is not opened!" << endl;
        return;
    }
    string s;                       // прочитаний рядок
    while (getline(fin, s))         // поки можна прочитати рядок
    {
        cout << s << endl;          // виводимо його на екран
    }
    cout << endl;
}


bool FindFourthDotFromEnd(char* fname, int& i, int& j)
{
    ifstream fin(fname);            // відкрили файл для зчитування
    if (!fin)                       // якщо файл не відкрито
        return false;

    string s;                       // прочитаний рядок
    int li[4], lj[4];               
    // (циклічний буфер)
    int k = 0;                      
    int line = 0;                   

    while (getline(fin, s))         
    {
        line++;                    
        for (unsigned pos = 0; pos < s.length(); pos++)    
            if (s[pos] == '.')
            {
                li[k % 4] = line;       
                lj[k % 4] = pos + 1;   
                k++;                   
            }
    }

    if (k < 4)                      
        return false;

    i = li[k % 4];                 
    j = lj[k % 4];                  
    return true;
}

int main()
{
    // text files
    char fname[100];                // ім'я файлу
    cout << "enter file name: "; cin >> fname;

    PrintTXT(fname);                // вивели вміст файлу на екран

    int i, j;
    if (FindFourthDotFromEnd(fname, i, j))
        cout << "i = " << i << ", j = " << j << endl;
    else
        cout << "The 4th dot from the end is not found "
        "(file is not opened or fewer than four dots)" << endl;

    return 0;
}
