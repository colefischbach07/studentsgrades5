/*
filename: studentsgrades5.cpp
programmer : Cole Fischbach
date : 2 / 26 / 2026
purpose :
Write a C++ program that reads student names and test scores from a data file, computes
each student’s average test score, assigns a letter grade based on a defined grading scale,
and outputs a formatted grade report.
The program must be modular and use parallel arrays and partially filled arrays so that it
does not assume a fixed number of students.

*/


#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

const int NUM_TESTS = 3;
const int MAX_STUDENTS = 100;


int readData(std::string names[], int scores[][NUM_TESTS], std::string filename);
void calculateAverages(const int scores[][NUM_TESTS], double averages[], int numStudents);
char getLetterGrade(double average);
void displayReport(const std::string names[], const double averages[], int numStudents);


int main()
{

    std::string names[MAX_STUDENTS];
    int scores[MAX_STUDENTS][NUM_TESTS];
    double averages[MAX_STUDENTS];

    std::string filename = "students.txt ";


    int numStudents = readData(names, scores, filename);

    if (numStudents > 0)
    {

        calculateAverages(scores, averages, numStudents);

        displayReport(names, averages, numStudents);
    }
    else
    {
        std::cerr << "No data processed Check if " << filename << " exists and is formatted correctly\n";
    }

    return 0;
}


int readData(std::string names[], int scores[][NUM_TESTS], std::string filename)
{
    std::ifstream inFile(filename);
    if (!inFile) return 0;

    int count = 0;

    while (count < MAX_STUDENTS && inFile >> names[count])
    {
        for (int j = 0; j < NUM_TESTS; j++)
        {
            inFile >> scores[count][j];
        }
        count++;
    }
    inFile.close();
    return count;
}



void calculateAverages(const int scores[][NUM_TESTS], double averages[], int numStudents)
{
    for (int i = 0; i < numStudents;   i++)
    {
        double sum = 0;
        for (int j = 0; j < NUM_TESTS;   j++)
        {
            sum += scores[i][j];
        }
        averages[i]  = sum /   NUM_TESTS;
    }
}



char getLetterGrade(double average)
{
    if (average >= 90) return ' A';
    if (average >= 80) return 'B';
    if (average >= 70) return 'C';
    if (average >= 60) return 'D';
    return 'F'  ;
}


void displayReport(const std::string names[], const double averages[], int numStudents)
{
    std::cout << "\n" << std::left << std::setw(20) << " Student Name "
        << std::setw(15) << " Average"
        <<"Grade " << std::endl;
    std::cout << std::string(45, '-') << std::endl  ;

    for (int i = 0; i < numStudents; i++)
    {
        std::cout << std::left << std::setw(20) << names[i]
            << std::fixed << std::setprecision(2) << std::setw(15) << averages[i]
            << getLetterGrade(averages[i]) << std::endl;
    }
}
