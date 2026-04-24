#include <iostream>
using namespace std;

class Question
{
public:
    string question;
    string optA, optB, optC, optD;
    char correct;
};
class Account
{
public:
    string accountNo;
    string name;
    string password;
    bool exists = false;
};

Question questions[100];
int count = 0;
Account teacherAccount[100];
Account studentAccount[100];
int teacherCount = 0;
int studentCount = 0;
int teacherNo = 100;
int studentNo = 100;

bool hasAnyAccount()
{
    return teacherCount > 0 || studentCount > 0;
}

void createAccount()
{
    char choice;

    cout << "\n--- Create Account ---\n";
    cout << "1. Teacher Account\n";
    cout << "2. Student Account\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == '1')
    {
        if (teacherCount >= 100)
        {
            cout << "Teacher account limit reached!\n";
            return;
        }

        teacherAccount[teacherCount].accountNo = "T" + to_string(teacherNo);
        teacherNo++;
        cout << "Enter teacher name: ";
        cin >> teacherAccount[teacherCount].name;
        cout << "Create teacher password: ";
        cin >> teacherAccount[teacherCount].password;
        teacherAccount[teacherCount].exists = true;
        cout << "Teacher account created successfully!\n";
        cout << "Teacher account no: " << teacherAccount[teacherCount].accountNo << endl;
        cout << "Teacher name: " << teacherAccount[teacherCount].name << endl;
        teacherCount++;
    }
    else if (choice == '2')
    {
        if (studentCount >= 100)
        {
            cout << "Student account limit reached!\n";
            return;
        }

        studentAccount[studentCount].accountNo = "S" + to_string(studentNo);
        studentNo++;
        cout << "Enter student name: ";
        cin >> studentAccount[studentCount].name;
        cout << "Create student password: ";
        cin >> studentAccount[studentCount].password;
        studentAccount[studentCount].exists = true;
        cout << "Student account created successfully!\n";
        cout << "Student account no: " << studentAccount[studentCount].accountNo << endl;
        cout << "Student name: " << studentAccount[studentCount].name << endl;
        studentCount++;
    }
    else
    {
        cout << "Invalid choice!\n";
    }
}

void addQuestion()
{
    if (count >= 100)
    {
        cout << "Question limit reached!\n";
        return;
    }

    Question q;
    cin.ignore();

    cout << "Enter Question: ";
    getline(cin, q.question);

    cout << "Option A: ";
    getline(cin, q.optA);

    cout << "Option B: ";
    getline(cin, q.optB);

    cout << "Option C: ";
    getline(cin, q.optC);

    cout << "Option D: ";
    getline(cin, q.optD);

    cout << "Correct Option (A/B/C/D): ";
    cin >> q.correct;

    questions[count] = q;
    count++;

    cout << "Question Added Successfully!\n";
}

void facultyMenu(string name)
{
    char choice;

    cout << "\nWelcome, Teacher " << name << "!\n";

    do
    {
        cout << "\n--- Teacher Menu ---\n";
        cout << "1. Add Question\n";
        cout << "2. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == '1')
            addQuestion();
        else if (choice != '2')
            cout << "Invalid choice!\n";

    } while (choice != '2');
}

void startQuiz()
{
    if (count == 0)
    {
        cout << "No questions available!\n";
        return;
    }

    int score = 0;
    char ans;
    char userAnswer;
    char correctAnswer;

    cout << "\n--- Quiz Started ---\n";

    for (int i = 0; i < count; i++)
    {
        Question q = questions[i];

        cout << "\nQ: " << q.question << endl;
        cout << "A. " << q.optA << endl;
        cout << "B. " << q.optB << endl;
        cout << "C. " << q.optC << endl;
        cout << "D. " << q.optD << endl;

        cout << "Your Answer: ";
        cin >> ans;

        userAnswer = ans;
        correctAnswer = q.correct;

        if (userAnswer >= 'a' && userAnswer <= 'z')
            userAnswer = userAnswer - 32;

        if (correctAnswer >= 'a' && correctAnswer <= 'z')
            correctAnswer = correctAnswer - 32;

        if (userAnswer == correctAnswer)
        {
            cout << "Correct!\n";
            score++;
        }
        else
        {
            cout << "Wrong! Correct answer: " << q.correct << endl;
        }
    }

    cout << "\nFinal Score: " << score << "/" << count << endl;
}

void studentMenu(string name)
{
    cout << "\nWelcome, Student " << name << "!\n";

    startQuiz();
}

void login()
{
    string accountNo, pass;
    int i;

    if (!hasAnyAccount())
    {
        cout << "No account found. Please create account first.\n";
        return;
    }

    cout << "Account no: ";
    cin >> accountNo;

    cout << "Password: ";
    cin >> pass;

    for (i = 0; i < teacherCount; i++)
    {
        if (accountNo == teacherAccount[i].accountNo &&
            pass == teacherAccount[i].password)
        {
            facultyMenu(teacherAccount[i].name);
            return;
        }
    }

    for (i = 0; i < studentCount; i++)
    {
        if (accountNo == studentAccount[i].accountNo &&
            pass == studentAccount[i].password)
        {
            studentMenu(studentAccount[i].name);
            return;
        }
    }

    cout << "Invalid account no or password.\n";
}

int main()
{
    char choice;

    do
    {
        cout << "\n===== QUIZ SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case '1':
            createAccount();
            break;
        case '2':
            login();
            break;
        case '3':
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != '3');

    return 0;
}
