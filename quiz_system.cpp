#include <iostream>
#include <string>
#include <iomanip>   // setw
#include <ctime>     // timer
#include <cstdlib>   // system()
using namespace std;

/* =====================================================
   EXAM QUIZ MANAGEMENT SYSTEM  (Console UI)
   Topics used: variables, if/switch, loops, functions, arrays
   ===================================================== */

// ---------- Settings ----------
const int MAX_Q = 20;      // max questions
const int MAX_S = 30;      // max registered students
const int MAX_R = 100;     // max saved results
const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";
const bool USE_COLOR = true;   // set false if colors look strange
int timeLimit = 120;           // quiz time in seconds

// ---------- Admin login lock ----------
const int MAX_TRIES = 3;       // wrong attempts allowed
const int LOCK_SECONDS = 30;   // lock time after too many wrong attempts
int failedTries = 0;           // wrong attempts so far
time_t lockUntil = 0;          // time when the lock ends

// ---------- Question bank (arrays) ----------
string question[MAX_Q];
string opt[MAX_Q][4];
int correct[MAX_Q];
int qCount = 0;

// ---------- Registered students (arrays) ----------
string regName[MAX_S];
string regRoll[MAX_S];
int stCount = 0;

// ---------- Results (arrays) ----------
string resName[MAX_R];
string resRoll[MAX_R];
int resScore[MAX_R];
int resTotal[MAX_R];
int resTime[MAX_R];
int resCount = 0;

// ---------- Colors ----------
string CYAN = "", GREEN = "", RED = "", YELLOW = "", GRAY = "", RESET = "";

void setupColors() {
    if (!USE_COLOR) return;
#ifdef _WIN32
    system("");   // turns on color support in newer Windows terminals
#endif
    CYAN = "\033[36m";
    GREEN = "\033[32m";
    RED = "\033[31m";
    YELLOW = "\033[33m";
    GRAY = "\033[90m";
    RESET = "\033[0m";
}

/* =====================================================
   UI HELPER FUNCTIONS
   ===================================================== */

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Same title box on every page + page name below it
void header(string pageName) {
    clearScreen();
    cout << CYAN;
    cout << "+----------------------------------------------+\n";
    cout << "|       EXAM QUIZ MANAGEMENT SYSTEM            |\n";
    cout << "+----------------------------------------------+\n";
    cout << RESET;
    cout << YELLOW << "  >> " << pageName << RESET << "\n\n";
}

void menuItem(int n, string text) {
    cout << "  " << CYAN << "[" << n << "] " << RESET << text << "\n";
}

void success(string msg) {
    cout << "\n  " << GREEN << "[OK] " << msg << RESET << "\n";
}

void error(string msg) {
    cout << "\n  " << RED << "[!] " << msg << RESET << "\n";
}

void pause() {
    string dummy;
    cout << "\n  " << GRAY << "Press Enter to continue..." << RESET;
    getline(cin, dummy);
}

string readLine(string prompt) {
    string s;
    cout << "  " << prompt;
    getline(cin, s);
    return s;
}

int readInt(string prompt) {
    int x;
    cout << "  " << prompt;
    if (!(cin >> x)) {          // user typed letters instead of number
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    cin.ignore(1000, '\n');
    return x;
}

// Progress bar like [#####-----]
string bar(int value, int total, int width) {
    int filled = 0;
    if (total > 0) filled = value * width / total;
    string s = "[";
    for (int i = 0; i < width; i++) {
        if (i < filled) s += "#";
        else s += "-";
    }
    s += "]";
    return s;
}

/* =====================================================
   SAMPLE DATA (so the system works right away)
   ===================================================== */

void loadSampleData() {
    question[0] = "Which symbol is used to end a statement in C++?";
    opt[0][0] = ":";  opt[0][1] = ";";  opt[0][2] = ".";  opt[0][3] = ",";
    correct[0] = 2;

    question[1] = "Which loop runs at least once?";
    opt[1][0] = "for";  opt[1][1] = "while";  opt[1][2] = "do-while";  opt[1][3] = "none";
    correct[1] = 3;

    question[2] = "Array index starts from?";
    opt[2][0] = "0";  opt[2][1] = "1";  opt[2][2] = "-1";  opt[2][3] = "2";
    correct[2] = 1;

    qCount = 3;

    regName[0] = "Demo Student";
    regRoll[0] = "101";
    stCount = 1;
}

/* =====================================================
   ADMIN FUNCTIONS
   ===================================================== */

void addQuestion() {
    header("Add Question");
    if (qCount >= MAX_Q) {
        error("Question bank is full!");
        pause();
        return;
    }
    question[qCount] = readLine("Question : ");
    for (int j = 0; j < 4; j++)
        opt[qCount][j] = readLine("Option " + to_string(j + 1) + "  : ");

    int ans;
    do {
        ans = readInt("Correct option (1-4): ");
    } while (ans < 1 || ans > 4);

    correct[qCount] = ans;
    qCount++;
    success("Question added!");
    pause();
}

void showQuestions() {
    if (qCount == 0) {
        cout << "  No questions yet.\n";
        return;
    }
    for (int i = 0; i < qCount; i++) {
        cout << "  " << CYAN << "Q" << i + 1 << ". " << RESET << question[i] << "\n";
        for (int j = 0; j < 4; j++) {
            cout << "      " << j + 1 << ") " << opt[i][j];
            if (correct[i] == j + 1)
                cout << GREEN << "   <-- correct" << RESET;
            cout << "\n";
        }
        cout << "\n";
    }
}

void viewQuestions() {
    header("All Questions (" + to_string(qCount) + ")");
    showQuestions();
    pause();
}

void deleteQuestion() {
    header("Delete Question");
    if (qCount == 0) {
        error("No questions to delete.");
        pause();
        return;
    }
    showQuestions();
    int n = readInt("Question number to delete: ");
    if (n < 1 || n > qCount) {
        error("Invalid number!");
        pause();
        return;
    }
    for (int i = n - 1; i < qCount - 1; i++) {
        question[i] = question[i + 1];
        correct[i] = correct[i + 1];
        for (int j = 0; j < 4; j++)
            opt[i][j] = opt[i + 1][j];
    }
    qCount--;
    success("Question deleted.");
    pause();
}

void addStudent() {
    header("Add Student");
    if (stCount >= MAX_S) {
        error("Student list is full!");
        pause();
        return;
    }
    string name = readLine("Name     : ");
    string roll = readLine("Roll no  : ");

    if (name == "" || roll == "") {
        error("All fields are required!");
        pause();
        return;
    }
    for (int i = 0; i < stCount; i++) {
        if (regRoll[i] == roll) {
            error("This roll number already exists!");
            pause();
            return;
        }
    }
    regName[stCount] = name;
    regRoll[stCount] = roll;
    stCount++;
    success("Student added!");
    pause();
}

void showStudents() {
    if (stCount == 0) {
        cout << "  No students yet.\n";
        return;
    }
    cout << CYAN << "  " << left << setw(5) << "#" << setw(18) << "Name"
         << "Roll No" << RESET << "\n";
    cout << "  ------------------------------------------\n";
    for (int i = 0; i < stCount; i++) {
        cout << "  " << left << setw(5) << i + 1 << setw(18) << regName[i]
             << regRoll[i] << "\n";
    }
}

void viewStudents() {
    header("Registered Students (" + to_string(stCount) + ")");
    showStudents();
    pause();
}

void deleteStudent() {
    header("Delete Student");
    if (stCount == 0) {
        error("No students to delete.");
        pause();
        return;
    }
    showStudents();
    cout << "\n";
    int n = readInt("Student number to delete: ");
    if (n < 1 || n > stCount) {
        error("Invalid number!");
        pause();
        return;
    }
    for (int i = n - 1; i < stCount - 1; i++) {
        regName[i] = regName[i + 1];
        regRoll[i] = regRoll[i + 1];
    }
    stCount--;
    success("Student deleted.");
    pause();
}

void setTimeLimit() {
    header("Quiz Time Limit");
    cout << "  Current time limit: " << timeLimit << " seconds\n\n";
    int t = readInt("New time limit (seconds): ");
    if (t < 10) {
        error("Time must be at least 10 seconds!");
    } else {
        timeLimit = t;
        success("Time limit updated.");
    }
    pause();
}

void viewResults() {
    header("Student Results");
    if (resCount == 0) {
        cout << "  No results yet.\n";
        pause();
        return;
    }
    cout << CYAN << "  " << left << setw(4) << "#" << setw(14) << "Name"
         << setw(10) << "Roll" << setw(8) << "Score" << setw(7) << "%"
         << setw(8) << "Time" << "Status" << RESET << "\n";
    cout << "  ----------------------------------------------------\n";
    for (int i = 0; i < resCount; i++) {
        int percent = resScore[i] * 100 / resTotal[i];
        cout << "  " << left << setw(4) << i + 1 << setw(14) << resName[i]
             << setw(10) << resRoll[i]
             << setw(8) << (to_string(resScore[i]) + "/" + to_string(resTotal[i]))
             << setw(7) << (to_string(percent) + "%")
             << setw(8) << (to_string(resTime[i]) + "s");
        if (percent >= 50) cout << GREEN << "PASS" << RESET << "\n";
        else cout << RED << "FAIL" << RESET << "\n";
    }
    pause();
}

void adminMenu() {
    int choice;
    do {
        header("Admin Panel");
        menuItem(1, "Add Question");
        menuItem(2, "View Questions");
        menuItem(3, "Delete Question");
        menuItem(4, "Add Student");
        menuItem(5, "View Students");
        menuItem(6, "Delete Student");
        menuItem(7, "Set Quiz Time Limit");
        menuItem(8, "View Student Results");
        menuItem(9, "Logout");
        cout << "\n";
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: addQuestion(); break;
            case 2: viewQuestions(); break;
            case 3: deleteQuestion(); break;
            case 4: addStudent(); break;
            case 5: viewStudents(); break;
            case 6: deleteStudent(); break;
            case 7: setTimeLimit(); break;
            case 8: viewResults(); break;
            case 9: break;
            default: error("Invalid choice!"); pause();
        }
    } while (choice != 9);
}

void adminLogin() {
    header("Admin Login");

    // check if the login is locked
    time_t now = time(0);
    if (now < lockUntil) {
        int remaining = (int)difftime(lockUntil, now);
        error("Admin login is locked! Try again in " + to_string(remaining) + " seconds.");
        pause();
        return;
    }

    string user = readLine("Username : ");
    string pass = readLine("Password : ");

    if (user == ADMIN_USER && pass == ADMIN_PASS) {
        failedTries = 0;            // correct, reset the counter
        adminMenu();
    } else {
        failedTries++;
        if (failedTries >= MAX_TRIES) {
            lockUntil = time(0) + LOCK_SECONDS;   // start the lock
            failedTries = 0;
            error("Too many wrong attempts! Admin login locked for "
                  + to_string(LOCK_SECONDS) + " seconds.");
        } else {
            error("Wrong username or password! Attempts left: "
                  + to_string(MAX_TRIES - failedTries));
        }
        pause();
    }
}

/* =====================================================
   STUDENT FUNCTIONS
   ===================================================== */

void takeQuiz(int s) {
    if (qCount == 0) {
        header("Quiz");
        error("No quiz available yet. Ask admin to add questions.");
        pause();
        return;
    }
    if (resCount >= MAX_R) {
        header("Quiz");
        error("Result storage is full!");
        pause();
        return;
    }

    header("Ready?");
    cout << "  Questions  : " << qCount << "\n";
    cout << "  Time limit : " << timeLimit << " seconds\n\n";
    cout << "  Timer starts when you press Enter.";
    pause();

    time_t startTime = time(0);
    int score = 0;
    bool timeUp = false;

    for (int i = 0; i < qCount; i++) {
        int left = timeLimit - (int)difftime(time(0), startTime);
        if (left <= 0) {
            timeUp = true;
            break;
        }

        header("Quiz in progress");
        cout << "  Question " << i + 1 << " of " << qCount << "   "
             << bar(i, qCount, 20) << "\n";
        cout << "  Time left: ";
        if (left <= 10) cout << RED;
        else cout << GREEN;
        cout << left << " sec" << RESET << "\n\n";

        cout << "  " << CYAN << "Q" << i + 1 << ". " << RESET << question[i] << "\n\n";
        for (int j = 0; j < 4; j++)
            cout << "     " << j + 1 << ") " << opt[i][j] << "\n";
        cout << "\n";

        int ans;
        do {
            ans = readInt("Your answer (1-4): ");
        } while (ans < 1 || ans > 4);

        if ((int)difftime(time(0), startTime) > timeLimit) {
            error("Time ran out before you answered! Not counted.");
            timeUp = true;
            pause();
            break;
        }

        if (ans == correct[i]) {
            success("Correct!");
            score++;
        } else {
            error("Wrong! Correct answer: " + to_string(correct[i]) + ") " + opt[i][correct[i] - 1]);
        }
        pause();
    }

    int taken = (int)difftime(time(0), startTime);
    if (taken > timeLimit) taken = timeLimit;
    int percent = score * 100 / qCount;

    // save result
    resName[resCount] = regName[s];
    resRoll[resCount] = regRoll[s];
    resScore[resCount] = score;
    resTotal[resCount] = qCount;
    resTime[resCount] = taken;
    resCount++;

    // show result
    header("Result");
    if (timeUp) cout << "  " << YELLOW << "Time was up! Unanswered questions not counted." << RESET << "\n\n";
    cout << "  Name       : " << regName[s] << "\n";
    cout << "  Roll No    : " << regRoll[s] << "\n";
    cout << "  Score      : " << score << " / " << qCount << "\n";
    cout << "  Percentage : " << percent << "%   " << bar(score, qCount, 20) << "\n";
    cout << "  Time taken : " << taken << " sec\n\n";
    if (percent >= 50) cout << "  Status     : " << GREEN << "PASS" << RESET << "\n";
    else cout << "  Status     : " << RED << "FAIL" << RESET << "\n";
    pause();
}

void myResults(int s) {
    header("My Results");
    bool found = false;
    for (int i = 0; i < resCount; i++) {
        if (resRoll[i] == regRoll[s]) {
            if (!found) {
                cout << CYAN << "  " << left << setw(8) << "Attempt" << setw(8) << "Score"
                     << setw(7) << "%" << setw(8) << "Time" << "Status" << RESET << "\n";
                cout << "  -------------------------------------\n";
            }
            found = true;
            int percent = resScore[i] * 100 / resTotal[i];
            cout << "  " << left << setw(8) << i + 1
                 << setw(8) << (to_string(resScore[i]) + "/" + to_string(resTotal[i]))
                 << setw(7) << (to_string(percent) + "%")
                 << setw(8) << (to_string(resTime[i]) + "s");
            if (percent >= 50) cout << GREEN << "PASS" << RESET << "\n";
            else cout << RED << "FAIL" << RESET << "\n";
        }
    }
    if (!found) cout << "  You have not attempted the quiz yet.\n";
    pause();
}

void studentMenu(int s) {
    int choice;
    do {
        header("Student Panel");
        cout << "  Welcome, " << GREEN << regName[s] << RESET
             << " (" << regRoll[s] << ")\n\n";
        menuItem(1, "Start Quiz");
        menuItem(2, "My Results");
        menuItem(3, "Logout");
        cout << "\n";
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: takeQuiz(s); break;
            case 2: myResults(s); break;
            case 3: break;
            default: error("Invalid choice!"); pause();
        }
    } while (choice != 3);
}

void studentLogin() {
    header("Student Login");
    string roll = readLine("Roll number : ");

    int found = -1;
    for (int i = 0; i < stCount; i++) {
        if (regRoll[i] == roll) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        error("Roll number not found!");
        pause();
    } else {
        studentMenu(found);
    }
}

/* =====================================================
   MAIN
   ===================================================== */

int main() {
    setupColors();
    loadSampleData();

    int choice;
    do {
        header("Main Menu");
        menuItem(1, "Student Login");
        menuItem(2, "Admin Login");
        menuItem(3, "Exit");
        cout << "\n  " << GRAY << "Demo student: 101   |   Demo admin: admin / admin123"
             << RESET << "\n";
        if (time(0) < lockUntil)
            cout << "  " << RED << "Admin login locked for "
                 << (int)difftime(lockUntil, time(0)) << " more seconds." << RESET << "\n";
        cout << "\n";
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: studentLogin(); break;
            case 2: adminLogin(); break;
            case 3: cout << "\n  Goodbye!\n\n"; break;
            default: error("Invalid choice!"); pause();
        }
    } while (choice != 3);

    return 0;
}
