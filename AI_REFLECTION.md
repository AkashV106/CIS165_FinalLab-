# AI_REFLECTION

**Tools:** I used Claude, an AI assistant. I wrote my own plan for the
program. Claude wrote the first version of the code, helped me plan and run the
tests, and corrected a mistake in its own test-checking script. I wrote the
README explanations in my own words and checked them against the code.

**One decision:** The program prints GPAs with two decimal places, so 3.8 shows
as 3.80. Claude suggested this and I kept it. It is the same value as 3.8, it
keeps the GPA column lined up, and it lets the average (3.44) show exactly.

**A specific check:** For Test 2 (the file already in sorted order), I checked
by hand first that the expected result should be the same five records in the
same order, because no name before the current one is ever greater, so nothing
shifts. Then I compared the program's output to that and it matched.

**Learning:** I learned how to sort data with insertion sort while keeping each
name, ID, and GPA together. I still need to practice sorting more so I can
write it in a more efficient way.
