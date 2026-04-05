/*
Name: Jahbari Dessout
Date: 10/10/25
Assignment: Resume Rater

Most larger companies have software programs that scan through
submitted resumes and select the best resumes as possible
interview clients.
The program will assume that there is a text file representing an
applicant’s resume as a text file. The resume text document
needs to be placed in the SRC folder of the project. You will make
this document up.
You will create another separate text file which will also be placed
in the SRC folder. This file will contain a bunch of keywords
separated by commas. No keyword will contain a comma. You
are to count the total times the keywords are found in the fake
resume.
Your program will simply output to the screen the count of
keywords with in the document that match the keywords.
In real life the higher the number the higher the chance that the
person (the owner of the resume) will get an interview.
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include <direct.h>



#define MAX_KEYWORDS 100
#define MAX_KEYWORD_LEN 50
#define RESUME_FILE "SRC/resume.txt"
#define KEYWORDS_FILE "SRC/keywords.txt"

void to_lowercase(char* str) {
    for (; *str; ++str) *str = tolower(*str);
}

// Function to count keyword occurrences in resume
int count_keyword_occurrences(const char* resume, const char* keyword) {
    int count = 0;
    const char* ptr = resume;
    size_t len = strlen(keyword);

    while ((ptr = strstr(ptr, keyword)) != NULL) {
        // Check word boundaries
        if ((ptr == resume || !isalnum(*(ptr - 1))) &&
            !isalnum(*(ptr + len))) {
            count++;
        }
        ptr += len;
    }
    return count;
}

int main() {
    printf("Current working directory: %s\n", _getcwd(NULL, 0));
    FILE* resume_fp = fopen(RESUME_FILE, "r");
    FILE* keywords_fp = fopen(KEYWORDS_FILE, "r");

    if (!resume_fp || !keywords_fp) {
        printf("Error opening files. Make sure they exist in the SRC folder.\n");
        return 1;
      }

    // Read keywords
    char keyword_line[500];
    fgets(keyword_line, sizeof(keyword_line), keywords_fp);
    fclose(keywords_fp);

    char* keywords[MAX_KEYWORDS];
    int keyword_count = 0;

    char* context = NULL;
    char* token = strtok_s(keyword_line, ",", &context);

    while (token && keyword_count < MAX_KEYWORDS) {
        keywords[keyword_count] = malloc(MAX_KEYWORD_LEN);
        if (!keywords[keyword_count]) {
            printf("Memory allocation failed for keyword %d.\n", keyword_count);
            for (int j = 0; j < keyword_count; j++) {
                free(keywords[j]);
            }
            fclose(resume_fp);
            return 1;
        }
        strncpy_s(keywords[keyword_count], MAX_KEYWORD_LEN, token, MAX_KEYWORD_LEN - 1);
        keywords[keyword_count][MAX_KEYWORD_LEN - 1] = '\0';
        keyword_count++;
        token = strtok_s(NULL, ",", &context);
    }

    // Read resume content
    fseek(resume_fp, 0, SEEK_END);
    long resume_size = ftell(resume_fp);
    rewind(resume_fp);

    char* resume_content = (char*)malloc(resume_size + 1);
    if (!resume_content) {
        printf("Memory allocation failed for resume content.\n");
        fclose(resume_fp);
        fclose(keywords_fp);
        return 1;
    }

    size_t read_size = fread(resume_content, 1, resume_size, resume_fp);
    resume_content[read_size] = '\0';  // Null-terminate the string

    // Count total keyword matches
    int total_matches = 0;
    for (int i = 0; i < keyword_count; i++) {
        int matches = count_keyword_occurrences(resume_content, keywords[i]);
        total_matches += matches;
    }

    printf("Total keyword matches found in resume: %d\n", total_matches);

    // Cleanup
    free(resume_content);
    for (int i = 0; i < keyword_count; i++) {
        free(keywords[i]);
    }

	system("Pause");
}