// structures.h - data structures and function prototypes (ROLE 2)
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <string>

const int MAX_SKILLS = 5;
const int MAX_CANDIDATES = 20;
const int MAX_JOBS = 10;
const int NAME_LEN = 30;
const int SKILL_LEN = 20;

// Education levels: 1 = Intermediate, 2 = Bachelors, 3 = Masters
struct Candidate {
    char name[NAME_LEN];
    char skills[MAX_SKILLS][SKILL_LEN];
    int skillCount;
    int education;
    int experience;   // in years
};

struct Job {
    char title[NAME_LEN];
    char skills[MAX_SKILLS][SKILL_LEN];   // required skills
    int skillCount;
    int minEducation;
    int minExperience;
};

// One candidate-job pair with its compatibility score
struct Match {
    const Candidate* cand;
    const Job* job;
    double score;
};

// ---------- data.cpp ----------
void loadSampleData(Candidate cands[], int* candCount, Job jobs[], int* jobCount);

// ---------- matching.cpp (ROLE 1) ----------
bool hasSkill(const Candidate* c, const char* skill);
double calculateScore(const Candidate* c, const Job* j);
int findMissingSkills(const Candidate* c, const Job* j, char missing[][SKILL_LEN]);

// ---------- ranking.cpp (ROLE 2) ----------
void swapMatch(Match* a, Match* b);
void sortMatches(Match* m, int n);
int rankJobsForCandidate(const Candidate* c, const Job jobs[], int jobCount, Match out[]);
int rankCandidatesForJob(const Job* j, const Candidate cands[], int candCount, Match out[]);

// ---------- display.cpp (ROLE 3) ----------
const char* educationName(int level);
void showCandidates(std::ostream& out, const Candidate* c, int n);
void showJobs(std::ostream& out, const Job* j, int n);
void showTopJobs(std::ostream& out, const Candidate* c, const Job jobs[], int jobCount, int topN);
void showTopCandidates(std::ostream& out, const Job* j, const Candidate cands[], int candCount, int topN);
void showMatrix(std::ostream& out, const Candidate cands[], int candCount, const Job jobs[], int jobCount);

// ---------- fileio.cpp (ROLE 2) ----------
int parseSkills(const std::string& line, char skills[][SKILL_LEN]);
void saveCandidates(const char* filename, const Candidate cands[], int count);
int loadCandidates(const char* filename, Candidate cands[], int maxCount);
void saveJobs(const char* filename, const Job jobs[], int count);
int loadJobs(const char* filename, Job jobs[], int maxCount);
void saveReport(const char* filename, const Candidate cands[], int candCount, const Job jobs[], int jobCount);

#endif
