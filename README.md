# CIS165_FinalLab-

**Course section:** CIS165-B030

Reads the five-record instructor practice file `student.txt` (name, ID, GPA),
sorts the records alphabetically by name with an insertion sort, and writes
them to `sorted_student.txt` in aligned columns, followed by the average GPA
(optional extension). All data is the instructor-provided practice data or
fictional test data; no real student information is used.

## Initial plan

My program reads the student records (name, ID, GPA) from `student.txt` into
three arrays, where the same index in all three arrays is the same student.
First I check that the file opened; if it did not, I print an error and stop.
Then I read the records one by one and sort them by name with insertion sort,
moving the ID and GPA along with each name so no record gets mixed up. Next I
find the average GPA by adding all the GPAs and dividing by the number of
students. Finally I write the sorted records to `sorted_student.txt` in a
clean table and print a message that the sorting is done.

## Files
- `sort_students.cpp` - the program
- `student.txt` - assigned five-record input
- `sorted_student.txt` - output from the final run
- `README.md` - this file
- `AI_REFLECTION.md` - reflection on AI use

## Compile and run

    g++ -std=c++17 -Wall -Wextra sort_students.cpp -o sort_students
    ./sort_students

`student.txt` must be in the working directory. The program creates
`sorted_student.txt` there. (If you run in OnlineGDB instead: choose C++17,
add `student.txt` with the additional-file feature, and click Run.)

## Output column widths
Name: 12 characters, left-aligned. ID: 8, right-aligned. GPA: 8, right-aligned,
2 decimal places (`setw`, with `fixed` and `setprecision(2)`).

## Test records

Environment for these runs: `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`,
compiled with `g++ -std=c++17 -Wall -Wextra`, which produced no warnings.
Expected results were written by hand before each run. Each run listed below
was compared against its expected records (names, IDs, and GPAs together).

> TODO before submitting: rerun these tests yourself in your own environment.
> If you do, replace the actual-output blocks with what you see and update the
> environment line above.

### Test 1: assigned five records
Input:

    Alex 1023 3.8
    Maria 1044 3.2
    John 1001 3.9
    Zoe 1066 2.7
    Brian 1033 3.6

Expected: Alex 1023 3.8; Brian 1033 3.6; John 1001 3.9; Maria 1044 3.2; Zoe 1066 2.7
(average GPA = (3.8 + 3.6 + 3.9 + 3.2 + 2.7) / 5 = 17.2 / 5 = 3.44)

Actual output:

    Name              ID     GPA
    Alex            1023    3.80
    Brian           1033    3.60
    John            1001    3.90
    Maria           1044    3.20
    Zoe             1066    2.70

    Average GPA:            3.44

Matches expected: **yes**

### Test 2: already sorted
Input: Alex 1023 3.8, Brian 1033 3.6, John 1001 3.9, Maria 1044 3.2, Zoe 1066 2.7 (one per line).
Expected: the same five records in the same order.
Actual output: the same five lines as Test 1 (average 3.44).
Matches expected: **yes**

### Test 3: reverse name order
Input: Zoe 1066 2.7, Maria 1044 3.2, John 1001 3.9, Brian 1033 3.6, Alex 1023 3.8 (one per line).
Expected: Alex 1023 3.8; Brian 1033 3.6; John 1001 3.9; Maria 1044 3.2; Zoe 1066 2.7.
Actual output: the same five sorted lines as Test 1 (average 3.44).
Matches expected: **yes**

### Test 4: my own fictional records
Input:

    Dana 2041 3.1
    Carl 2017 2.9
    Finn 2062 2.4
    EllaMae 2088 4.0
    Ben 2005 3.5

Expected: Ben 2005 3.5; Carl 2017 2.9; Dana 2041 3.1; EllaMae 2088 4.0; Finn 2062 2.4
(average = (3.5 + 2.9 + 3.1 + 4.0 + 2.4) / 5 = 15.9 / 5 = 3.18)

Actual output:

    Name              ID     GPA
    Ben             2005    3.50
    Carl            2017    2.90
    Dana            2041    3.10
    EllaMae         2088    4.00
    Finn            2062    2.40

    Average GPA:            3.18

Matches expected: **yes**

### Test 5: student.txt missing
Setup: `student.txt` removed from the working directory and any old
`sorted_student.txt` deleted first.
Expected: a clear file-open error, no success message, no output file.
Actual console output:

    Error: could not open input file 'student.txt'. Make sure it is in the working directory.

Exit code was 1 and `sorted_student.txt` was not created.
Matches expected: **yes**

### Test 6: final run with the assigned student.txt
The assigned `student.txt` in this repository was unchanged, and the program
was recompiled and rerun from this folder. The generated `sorted_student.txt`
is the Test 1 output above and is committed in this repository.
Matches expected: **yes**

### Restored changes and corrections
Tests 1-5 used a separate scratch copy of the program, so the repository's
`student.txt` was never edited or renamed. In that scratch folder the
input file was replaced for each test and removed for Test 5. A correction
during testing: my first comparison script wrongly counted the
"Average GPA" line as a record and reported mismatches. I fixed that filter
in the comparison script (not in the program) and reran all tests, which are
the results recorded above.

## Explanation answers (write these in your own words)

**1. How do you read the three fields, and how do you keep each record together during sorting?**

I read the three fields with the extraction operator in one statement:
`inputFile >> names[count] >> ids[count] >> gpas[count]`. This reads the name
first, then the ID, then the GPA, because that is the order in the file. I keep
each record together by using the same index in all three arrays, so
`names[0]`, `ids[0]`, and `gpas[0]` are all for the same student. During
sorting, whenever I move a name to a new position, I also move the ID and GPA
to the same position, so the record never gets separated.

**2. Name the sorting algorithm and trace one pass or insertion with the assigned records.**

I used insertion sort. It takes one student at a time and inserts them into
the correct place in the part that is already sorted. For example, when Alex
and Maria are already sorted and John comes next, I compare John with Maria
first. John comes before Maria alphabetically, so Maria shifts one position to
the right. Then I compare John with Alex. John comes after Alex, so he stops
there and is inserted between Alex and Maria. Now the sorted part is Alex,
John, Maria.

**3. How do you ensure an already sorted file and a reverse-ordered file both work?**

Insertion sort works for both cases because of the `while` loop condition. If
the file is already sorted, the name before is never greater than the current
name, so nothing shifts and each student stays in place. If the file is in
reverse order, every name before is greater, so all of them shift right and the
current student goes to the front. Either way the final result is sorted
correctly.

**4. How do fstream, setw, your working directory, and the file-open checks affect the result? Show the average calculation.**

I use `ifstream` to open `student.txt` for reading and `ofstream` to create
`sorted_student.txt`. I only give file names, not full paths, so `student.txt`
must be in the folder where the program runs or it will not be found. I check
`is_open()` on both files: if the input file does not open, I print an error
and stop instead of running with no data, and if the output file cannot be
created, I print an error so I know no sorted file was written. I use `setw`
to give each column a fixed width so the names, IDs, and GPAs line up, and
`fixed` with `setprecision(2)` so every GPA shows two decimal places. For the
average, I add the five GPAs to get the total and divide by the record count:
17.2 / 5 = 3.44.
