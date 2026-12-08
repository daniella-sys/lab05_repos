// Лабораторна робота № 12.2. A Послідовний пошук у бінарному файлі
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// спеціальність - перелік
enum Speciality
{
    COMPUTER_SCIENCE,           // Комп'ютерні науки
    INFORMATICS,                // Інформатика
    MATH_ECONOMICS,             // Математика та економіка
    PHYSICS_INFORMATICS,        // Фізика та інформатика
    LABOR_TRAINING              // Трудове навчання
};

// інформація про студента
struct Student
{
    char surname[32];           // прізвище
    int course;                 // курс
    Speciality speciality;      // спеціальність
    int physics;                // оцінка з фізики
    int math;                   // оцінка з математики
    int informatics;            // оцінка з інформатики
};


const char* SpecialityName(Speciality s)
{
    switch (s)
    {
    case COMPUTER_SCIENCE:      return "Computer Science";
    case INFORMATICS:           return "Informatics";
    case MATH_ECONOMICS:        return "Math and Economics";
    case PHYSICS_INFORMATICS:   return "Physics and Inform.";
    case LABOR_TRAINING:        return "Labor Training";
    }
    return "?";
}


double StudentAverage(const Student& s)
{
    return (s.physics + s.math + s.informatics) / 3.0;
}

int InputInt(const char* prompt, int lo, int hi)
{
    int x;
    while (true)
    {
        cout << prompt;
        if (cin >> x && x >= lo && x <= hi)
            return x;
        cin.clear();                                        
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "wrong value, enter number from " << lo << " to " << hi << endl;
    }
}

Speciality InputSpeciality()
{
    for (int k = COMPUTER_SCIENCE; k <= LABOR_TRAINING; k++)
        cout << "  " << k << " - " << SpecialityName((Speciality)k) << endl;
    return (Speciality)InputInt("speciality: ", COMPUTER_SCIENCE, LABOR_TRAINING);
}

Student InputStudent()
{
    Student s;
    cout << "surname: ";
    cin >> setw(sizeof(s.surname)) >> s.surname;
    s.course = InputInt("course (1-6): ", 1, 6);
    s.speciality = InputSpeciality();
    s.physics = InputInt("physics grade (1-5): ", 1, 5);
    s.math = InputInt("math grade (1-5): ", 1, 5);
    s.informatics = InputInt("informatics grade (1-5): ", 1, 5);
    return s;
}

void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);          
    if (!fout)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    char ch;                                    
    do
    {
        Student s = InputStudent();             
        fout.write((char*)&s, sizeof(s));       
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}


void PrintTableLine()
{
    cout << "+------+------------------+--------+------------------------+"
        << "---------+---------+-------------+" << endl;
}

void PrintTableHeader()
{
    cout << "Table of students" << endl;
    PrintTableLine();
    cout << "| " << right << setw(4) << "No"
        << " | " << left << setw(16) << "Surname"
        << " | " << right << setw(6) << "Course"
        << " | " << left << setw(22) << "Speciality"
        << " | " << right << setw(7) << "Physics"
        << " | " << setw(7) << "Math"
        << " | " << setw(11) << "Informatics"
        << " |" << endl;
    PrintTableLine();
}

void PrintTableRow(const Student& s, int number)
{
    cout << "| " << right << setw(4) << number
        << " | " << left << setw(16) << s.surname
        << " | " << right << setw(6) << s.course
        << " | " << left << setw(22) << SpecialityName(s.speciality)
        << " | " << right << setw(7) << s.physics
        << " | " << setw(7) << s.math
        << " | " << setw(11) << s.informatics
        << " |" << endl;
}

void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);          
    if (!fin)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    PrintTableHeader();
    Student s;                                  // прочитана структура
    int number = 0;                             // порядковий номер студента
    while (fin.read((char*)&s, sizeof(s)))      // поки можна прочитати структуру
        PrintTableRow(s, ++number);
    PrintTableLine();
    cout << endl;
}

bool FindMinAverageBIN(char* fname, double& minAvg)
{
    ifstream f(fname, ios::binary);             
    if (!f)
        return false;

    Student s;                                  
    bool found = false;                        
    while (f.read((char*)&s, sizeof(s)))       
    {
        double avg = StudentAverage(s);        
        if (!found || avg < minAvg)            
        {
            minAvg = avg;
            found = true;
        }
    }
    return found;
}

bool CountGoodBIN(char* fname, int& physics, int& math, int& informatics)
{
    ifstream f(fname, ios::binary);             
    if (!f)
        return false;

    physics = math = informatics = 0;
    Student s;                                 
    while (f.read((char*)&s, sizeof(s)))        
    {
        if (s.physics == 4)     physics++;
        if (s.math == 4)        math++;
        if (s.informatics == 4) informatics++;
    }
    return true;
}

int main()
{
    char fname[100];                            
    cout << "enter file name: "; cin >> fname;

    CreateBIN(fname);                           
    PrintBIN(fname);                           

    double minAvg;
    if (FindMinAverageBIN(fname, minAvg))
        cout << "lowest average mark: " << fixed << setprecision(2) << minAvg << endl;
    else
        cout << "no data to calculate average mark" << endl;

    int physics, math, informatics;
    if (CountGoodBIN(fname, physics, math, informatics))
    {
        cout << "number of marks 'good' (4):" << endl;
        cout << "  physics:     " << physics << endl;
        cout << "  math:        " << math << endl;
        cout << "  informatics: " << informatics << endl;
    }

    return 0;
}
