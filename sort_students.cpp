
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAX_STUDENTS = 100;
const int NAME_WIDTH = 12;
const int ID_WIDTH = 8;
const int GPA_WIDTH = 8;
const int GPA_DECIMALS = 2;
const string INPUT_FILE_NAME = "student.txt";
const string OUTPUT_FILE_NAME = "sorted_student.txt";


int readStudents(ifstream& inputFile, string names[], int ids[], double gpas[])
{
    int count = 0;
    while (count < MAX_STUDENTS &&
           inputFile >> names[count] >> ids[count] >> gpas[count])
    {
        count++;
    }
    return count;
}

void insertionSortByName(string names[], int ids[], double gpas[], int count)
{
    for (int i = 1; i < count; i++)
    {
        string currentName = names[i];
        int currentId = ids[i];
        double currentGpa = gpas[i];

        int j = i - 1;
        while (j >= 0 && names[j] > currentName)
        {
            names[j + 1] = names[j];
            ids[j + 1] = ids[j];
            gpas[j + 1] = gpas[j];
            j--;
        }

        names[j + 1] = currentName;
        ids[j + 1] = currentId;
        gpas[j + 1] = currentGpa;
    }
}

int main()
{
    string names[MAX_STUDENTS];
    int ids[MAX_STUDENTS];
    double gpas[MAX_STUDENTS];

    ifstream inputFile(INPUT_FILE_NAME);
    if (!inputFile.is_open())
    {
        cout << "Error: could not open input file '" << INPUT_FILE_NAME
             << "'. Make sure it is in the working directory." << endl;
        return 1;
    }

    int studentCount = readStudents(inputFile, names, ids, gpas);
    bool stoppedEarly = !inputFile.eof() && studentCount < MAX_STUDENTS;
    inputFile.close();

    if (studentCount == 0)
    {
        cout << "Error: no student records were read from '"
             << INPUT_FILE_NAME << "'." << endl;
        return 1;
    }
    if (stoppedEarly)
    {
        cout << "Warning: a record in '" << INPUT_FILE_NAME
             << "' was incomplete or badly formatted. Only " << studentCount
             << " records were read." << endl;
    }

    insertionSortByName(names, ids, gpas, studentCount);

    double gpaTotal = 0.0;
    for (int i = 0; i < studentCount; i++)
    {
        gpaTotal += gpas[i];
    }
    double averageGpa = gpaTotal / studentCount;

    ofstream outputFile(OUTPUT_FILE_NAME);
    if (!outputFile.is_open())
    {
        cout << "Error: could not create output file '" << OUTPUT_FILE_NAME
             << "'. No sorted file was written." << endl;
        return 1;
    }

    outputFile << fixed << setprecision(GPA_DECIMALS);
    outputFile << left << setw(NAME_WIDTH) << "Name"
               << right << setw(ID_WIDTH) << "ID"
               << setw(GPA_WIDTH) << "GPA" << '\n';

    for (int i = 0; i < studentCount; i++)
    {
        outputFile << left << setw(NAME_WIDTH) << names[i]
                   << right << setw(ID_WIDTH) << ids[i]
                   << setw(GPA_WIDTH) << gpas[i] << '\n';
    }

    outputFile << '\n'
               << left << setw(NAME_WIDTH + ID_WIDTH) << "Average GPA:"
               << right << setw(GPA_WIDTH) << averageGpa << '\n';

    outputFile.close();
    if (outputFile.fail())
    {
        cout << "Error: a problem occurred while writing '"
             << OUTPUT_FILE_NAME << "'." << endl;
        return 1;
    }

    cout << "Sorted " << studentCount << " records by name. Results saved to '"
         << OUTPUT_FILE_NAME << "'." << endl;
    return 0;
}
