#include <stdio.h>
#include <stdlib.h>

// function declaration
void processTemperatureData(const char* inputFile, const char* outputFile, int startYear, int endYear, int skipYears); // function that is called to help sort .txt files

int main() {
    FILE *file = fopen("GlobalTemperatures.csv", "r"); // if statement to provide an error message if CSV file cannot open
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1; 
    }

    // Question 1
    char line[1024]; // buffer to hold each line from the file
    double yearlySum = 0; // sum of temperatures for the current year
    int currentYear = 1759, count = 0; // current year and count of variables
   // read each line from file
    while (fgets(line, sizeof(line), file)) {
        int year;
        double temp;
   // parse each line from the file     
        sscanf(line, "%d-%*d-%*d,%lf", &year, &temp);
       
   // check if the year is within the desired range and different from the current year
        if (year >= 1760 && year <= 2015) { // if statement to compare the earliest year to oldest year
            if (year != currentYear) {
   // if the current year is within the desired range, print the average temperature
                if (currentYear >= 1760) {
                    printf("%d: %.2lf\n", currentYear, yearlySum / count);
                }
                yearlySum = temp;  // reset the sum and count for the new year

                count = 1;
                currentYear = year;
            } else { // if the year is the same, add the temperature to the sum and increment the count
                yearlySum += temp;
                count++;
            }
        }
    }
    // print the average for the last year
    printf("%d: %.2lf\n", currentYear, yearlySum / count);
    
    
    // Question 2
    rewind(file); // opens the file again
    double sum18th = 0, sum19th = 0, sum20th = 0, sum21st = 0;
    int count18th = 0, count19th = 0, count20th = 0, count21st = 0; // initialize variables
    while (fgets(line, sizeof(line), file)) {
        int year;
        double temp;
        sscanf(line, "%d-%*d-%*d,%lf", &year, &temp);
        if (year >= 1760 && year <= 2015) {
            if (year >= 1760 && year < 1800) {
                sum18th += temp;
                count18th++;
            } else if (year >= 1800 && year < 1900) {
                sum19th += temp;
                count19th++;
            } else if (year >= 1900 && year < 2000) {
                sum20th += temp;
                count20th++;
            } else if (year >= 2000 && year <= 2015) {
                sum21st += temp;
                count21st++; // if statements to calculate averages of the centuries
            }
        }
    }
    // calculate and print averages
    double avg18th = sum18th / count18th;
    double avg19th = sum19th / count19th;
    double avg20th = sum20th / count20th;
    double avg21st = sum21st / count21st;
    printf("Average land temperature for the 18th century: %.2lf\n", avg18th);
    printf("Average land temperature for the 19th century: %.2lf\n", avg19th);
    printf("Average land temperature for the 20th century: %.2lf\n", avg20th);
    printf("Average land temperature for the 21st century: %.2lf\n", avg21st);


    // Question 3
    rewind(file); 
    double monthlySum[12] = {0};
    int monthlyCount[12] = {0};
    while (fgets(line, sizeof(line), file)) {
        int year, month;
        double temp; // initialize variables
        sscanf(line, "%d-%d-%*d,%lf", &year, &month, &temp);
        if (year >= 1900 && year <= 2015) {
            month--;
            monthlySum[month] += temp;
            monthlyCount[month]++;
        }
    }
    
    printf("Monthly Averages:\n"); // calculate and print monthly averages
    for (int i = 0; i < 12; i++) { // for loop that counts to 12 months 
        double avg = monthlySum[i] / monthlyCount[i];
        printf("Month %d: %.2lf\n", i + 1, avg);
    }

    // Question 4
    rewind(file); 
    double hottestTemp = -9999.0;
    double coldestTemp = 9999.0;
    char hottestMonth[20];
    char coldestMonth[20]; //initialize variables
    while (fgets(line, sizeof(line), file)) {
        int year, month;
        double temp;
        sscanf(line, "%d-%d-%*d,%lf", &year, &month, &temp);
        if (year >= 1900 && year <= 2015) {
            if (temp > hottestTemp) { 
                hottestTemp = temp; // loop statement to compare temps with each other and single out the highest one
                snprintf(hottestMonth, sizeof(hottestMonth), "%02d-%04d", month, year);
            }
            if (temp < coldestTemp) { 
                coldestTemp = temp; // loop statement to compare temps with each other and single out the lowest one
                snprintf(coldestMonth, sizeof(coldestMonth), "%02d-%04d", month, year);
            }
        }
    }
    printf("Hottest month recorded: %s\n", hottestMonth);
    printf("Coldest month recorded: %s\n", coldestMonth);

    // Question 5
    rewind(file); // reset the file pointer to the beginning of the file
    yearlySum = 0;
    currentYear = 1759, count = 0;
    double hottestYearlyTemp = -9999.0;
    double coldestYearlyTemp = 9999.0;
    int hottestYear = 0;
    int coldestYear = 0; //initialize variables
    while (fgets(line, sizeof(line), file)) {
        int year;
        double temp;
        sscanf(line, "%d-%*d-%*d,%lf", &year, &temp); // parse the year and temperature from the line
        if (year >= 1760 && year <= 2015) { // check if the year is within the desired range
            if (year != currentYear) { // if the year is different from the current year
                if (currentYear >= 1760) { // if the current year is within the desired range
                    printf("%d: %.2lf\n", currentYear, yearlySum / count);
                    if (yearlySum / count > hottestYearlyTemp) {
                        hottestYearlyTemp = yearlySum / count; // if statement to calculate average of hottest years
                        hottestYear = currentYear;
                    }
                    if (yearlySum / count < coldestYearlyTemp) {
                        coldestYearlyTemp = yearlySum / count; // if statement to calculate average of coldest years
                        coldestYear = currentYear;
                    }
                }
                yearlySum = temp;  // reset the sum and count for the new year

                count = 1;
                currentYear = year;
            } else { // if the year is the same, add the temperature to the sum and increment the count
                yearlySum += temp;
                count++;
            }
        }
    }
    // print the average for the last years
    printf("%d: %.2lf\n", currentYear, yearlySum / count);
    // print the hottest and coldest years
    printf("Hottest year: %d (%.2lf)\n", hottestYear, hottestYearlyTemp);
    printf("Coldest year: %d (%.2lf)\n", coldestYear, coldestYearlyTemp);

    fclose(file); // close the file


    // Questions 6-11
    processTemperatureData("GlobalTemperatures.csv", "Q6_file.txt", 1760, 2015, 0); // call function denoted eariler to create txt files
    processTemperatureData("GlobalTemperatures.csv", "Q7_file.txt", 1800, 1999, 0);
    processTemperatureData("GlobalTemperatures.csv", "Q8_file_1.txt", 1850, 2015, 0);
    processTemperatureData("GlobalTemperatures.csv", "Q8_file_2.txt", 1850, 2015, 2);
    processTemperatureData("GlobalTemperatures.csv", "Q8_file_3.txt", 1850, 2015, 4);
    processTemperatureData("GlobalTemperatures.csv", "Q9_file.txt", 2000, 2015, 0);
	processTemperatureData("GlobalTemperatures.csv", "Q10_file.txt", 1850, 2015, 0);
	processTemperatureData("GlobalTemperatures.csv", "Q11_file.txt", 1850, 2015, 2);


    return 0;
}

// function definition
void processTemperatureData(const char* inputFile, const char* outputFile, int startYear, int endYear, int skipYears) {
    FILE *file = fopen(inputFile, "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        exit(1);
    }

    FILE *output = fopen(outputFile, "w");
    if (output == NULL) {
        printf("Error opening the file.\n");
        exit(1);
    }

    char line[1024];
    double yearlySum = 0;
    int currentYear = startYear, count = 0;

    while (fgets(line, sizeof(line), file)) {
        int year;
        double temp;

        sscanf(line, "%d-%*d-%*d,%lf", &year, &temp);

        if (year >= startYear && year <= endYear) {
            if (year != currentYear) {
                if (count > 0) { // ensure count is greater than 0 before calculating average
                    fprintf(output, "%d: %.2lf\n", currentYear, yearlySum / count);
                } else {
                    fprintf(output, "%d: No data\n", currentYear); // case when count is 0
                }
                yearlySum = temp;
                count = 1;
                currentYear = year;
            } else {
                yearlySum += temp;
                count++;
            }
        }
    }

    // print the average for the last year if count is greater than 0
    if (count > 0) {
        fprintf(output, "%d: %.2lf\n", currentYear, yearlySum / count);
    } else {
        fprintf(output, "%d: No data\n", currentYear); // handle case when count is 0
    }

    fclose(file);
    fclose(output);
}
