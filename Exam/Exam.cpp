#include <iostream>
#include <fstream>
#include <conio.h>
#include <iomanip>
#include <list>
#include <vector>
#include <string>
using namespace std;

/*
    Admin's login = "Admin"
    Admin's password = "123"
*/

struct PIB
{
    string firstName;
    string lastName;
    string middleName;
};

#pragma region TestClasses
class TestResult
{
    int mark;
    string userName;
    string testName;
    string categoryName;
    vector<string> questions;
    vector<bool> correctAnswered;
public:
    TestResult() :mark(0), userName("NONE"), testName("NONE") {}
    TestResult(string user, string test, string category) : mark(0), userName(user), testName(test), categoryName(category) {}

    void setMark(int newMark) { mark = newMark; }

    string getTestName() { return testName; }
    string getUserName() { return userName; }
    string getCategory() { return categoryName; }

    void AddQuestionsResult(string question, bool isCorrect)
    {
        questions.push_back(question);
        correctAnswered.push_back(isCorrect);
    }

    void ShowResult()
    {
        int countCorrectAnswers = 0;

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test's category            | " << categoryName << endl;
        cout << "Results from test          | " << testName << endl;
        cout << "Test has been done by      | " << userName << endl;
        cout << "---------------------------" << "+" << "--------------------------------------" << endl;

        for (int i = 0; i < correctAnswered.size(); i++)
        {
            if (correctAnswered[i])
                countCorrectAnswers++;
        }
        cout << "Answered correctly         | " << countCorrectAnswers << " out of " << correctAnswered.size() << " questions" << endl;
        double percent = 0;
        if (!correctAnswered.empty())
        {
            percent = (double)countCorrectAnswers / correctAnswered.size() * 100;
        }

        cout << "Percent of correct answers | " << percent << "%" << endl;
        cout << "Mark for the test          | " << mark << endl;
        cout << "------------------------------------------------------------------" << endl;
        cout << endl;
    }

    void Save(ofstream& out)
    {
        out << mark << endl;
        out << userName << endl;
        out << testName << endl;
        out << categoryName << endl;
        out << questions.size() << endl;
        for (int i = 0; i < questions.size(); i++)
        {
            out << questions[i] << endl;
            out << correctAnswered[i] << endl;
        }
    }
    void Read(ifstream& in)
    {
        questions.clear();
        correctAnswered.clear();
        int questionsSize;

        in >> mark;
        in >> userName;
        in >> testName;
        in >> categoryName;
        in >> questionsSize;
        in.ignore();
        for (int i = 0; i < questionsSize; i++)
        {
            string question;
            bool isCorrect;

            getline(in, question);
            in >> isCorrect;
            in.ignore();

            questions.push_back(question);
            correctAnswered.push_back(isCorrect);
        }
    }
};
class Question
{
    string questionName;
    vector<string> answers;
    int correctAnswer;
public:
    Question() :questionName("NONE"), correctAnswer(-1) {}
    Question(string question) :questionName(question), correctAnswer(-1) {}

    void setCorrectAnswer(int corAnswer) { correctAnswer = corAnswer; }

    string getQuestion() { return questionName; }
    int getCorrectAnswer() { return correctAnswer; }
    int getAnswersSize() { return (int)answers.size(); }

    string getAnswer(int answerIndex) { return answers[answerIndex]; }

    void AddAnswer(string answer)
    {
        answers.push_back(answer);
    }
    void setNewAnswer(int answerIndex, string newAnswer)
    {
        answers[answerIndex] = newAnswer;
    }
    void setNewQuestion(string newQuestion)
    {
        questionName = newQuestion;
    }
    void ShowAnswers()
    {
        for (int i = 0; i < answers.size(); i++)
        {
            cout << i << " - " << answers[i] << endl;
        }
    }
    void Save(ofstream& out)
    {
        out << questionName << endl;
        out << answers.size() << endl;
        for (int i = 0; i < answers.size(); i++)
        {
            out << answers[i] << endl;
        }
        out << correctAnswer << endl;
    }
    void Read(ifstream& in)
    {
        int answerSize;
        getline(in, questionName);
        in >> answerSize;
        in.ignore();
        answers.clear();
        for (int i = 0; i < answerSize; i++)
        {
            string answer;
            getline(in, answer);
            answers.push_back(answer);
        }
        in >> correctAnswer;
        in.ignore();
    }
};
class Test
{
protected:
    int mark;
    string testName;
    vector<Question> questions;
public:
    Test() :mark(0), testName("NONE") {}
    Test(string name) :mark(0), testName(name) {}
    Test(string name, vector<Question>questions) :
        mark(0), testName(name), questions(questions) {
    }

    string getName() { return testName; }
    int getQuestionSize() { return (int)questions.size(); }
    Question& getQuestion(int questionIndex) { return questions[questionIndex]; }

    void AddQuestion(string question)
    {
        questions.push_back(Question(question));
    }

    void AddAnswer(int questionIndex, string answer)
    {
        questions[questionIndex].AddAnswer(answer);
    }

    void setCorrectAnswer(int questionIndex, int answerIndex)
    {
        questions[questionIndex].setCorrectAnswer(answerIndex);
    }

    void DeleteQuestion(int questionIndex)
    {
        questions.erase(questions.begin() + questionIndex);
    }

    void ChangeQuestion(int questionIndex, string newQuestion)
    {
        questions[questionIndex].setNewQuestion(newQuestion);
    }

    void ChangeAnswer(int questionIndex, int answerIndex, string newAnswer)
    {
        questions[questionIndex].setNewAnswer(answerIndex, newAnswer);
    }

    void ShowQuestions()
    {
        for (int i = 0; i < questions.size(); i++)
        {
            cout << "Question " << i + 1 << " - " << questions[i].getQuestion() << endl;
        }
    }

    void ShowQuestionAnswers(int questionIndex)
    {
        questions[questionIndex].ShowAnswers();
    }

    void Save()
    {
        ofstream out("Test.txt");

        out << testName << endl;
        out << questions.size() << endl;

        for (int i = 0; i < questions.size(); i++)
        {
            questions[i].Save(out);
        }
        out.close();
    }
    void SaveForCategory(ofstream& out)
    {
        out << testName << endl;
        out << questions.size() << endl;

        for (int i = 0; i < questions.size(); i++)
        {
            questions[i].Save(out);
        }
    }
    void ReadForCategory(ifstream& in)
    {
        questions.clear();
        int questionsSize;
        getline(in, testName);
        in >> questionsSize;
        in.ignore();
        for (int i = 0; i < questionsSize; i++)
        {
            Question tempQuestion;
            tempQuestion.Read(in);
            questions.push_back(tempQuestion);
        }
    }

    TestResult StartTest(string userName, string categoryName)
    {
        int mark = 0;
        int choice = -1;
        TestResult result(userName, testName, categoryName);

        system("cls");
        cout << "---Starting " << testName << " test---" << endl << endl;
        for (int i = 0; i < questions.size(); i++)
        {
            cout << "Question " << i + 1 << endl << endl;
            cout << questions[i].getQuestion() << endl;

            while (true)
            {
                while (true)
                {   
                    questions[i].ShowAnswers();
                    cout << "\nEnter your option : "; cin >> choice;

                    if (cin.fail())
                    {
                        system("cls");
                        cout << "Enter numbers!" << endl;
                        cin.clear();
                        cin.ignore(100, '\n');
                        continue;
                    }
                    break;
                }

                if (choice < 0 || choice >= questions[i].getAnswersSize())
                {
                    system("cls");
                    cout << "No such option! Try again!" << endl;
                    continue;
                }

                if (choice != questions[i].getCorrectAnswer())
                {
                    system("cls");
                    cout << "Incorrect!" << endl;
                    result.AddQuestionsResult(questions[i].getQuestion(), false);
                }
                else
                {
                    system("cls");
                    mark++;
                    cout << "Correct!" << endl;
                    result.AddQuestionsResult(questions[i].getQuestion(), true);
                }
                break;
            }
        }
        int finalMark = (mark * 12) / questions.size();
        result.setMark(finalMark);
        return result;
    }
};
class Category
{
    string name;
    vector<Test> tests;
public:
    Category() :name() {}
    Category(string name) :name(name) {}
    Category(string name, vector<Test> tests) :name(name), tests(tests) {}

    string getName() { return name; }
    int getTestSize() { return (int)tests.size(); }
    Test& getTest(int index) { return tests[index]; }

    void ShowTests()
    {
        for (int i = 0; i < tests.size(); i++)
        {
            cout << "Test - " << tests[i].getName() << endl << endl;
        }
        cout << endl;
    }

    void AddTest(const Test& test)
    {
        tests.push_back(test);
    }
    void DeleteTest(string name)
    {
        for (int i = 0; i < tests.size(); i++)
        {
            if (tests[i].getName() == name)
            {
                tests.erase(tests.begin() + i);
                return;
            }
        }
    }
    void Save()
    {
        ofstream out("Category.txt");
        out << name << endl;
        out << tests.size() << endl;
        for (int i = 0; i < tests.size(); i++)
        {
            tests[i].SaveForCategory(out);
        }
        out.close();

    }
    void SaveSystem(ofstream& out)
    {
        out << name << endl;
        out << tests.size() << endl;
        for (int i = 0; i < tests.size(); i++)
        {
            tests[i].SaveForCategory(out);
        }
    }
    void ReadSystem(ifstream& in)
    {
        tests.clear();
        int testsSize;
        getline(in, name);
        in >> testsSize;
        in.ignore();
        for (int i = 0; i < testsSize; i++)
        {
            Test tempTest;
            tempTest.ReadForCategory(in);
            tests.push_back(tempTest);
        }
    }
    bool Read()
    {
        tests.clear();
        int testsSize;
        ifstream in("Category.txt");
        if (!in.is_open())return false;
        getline(in, name);
        in >> testsSize;
        in.ignore();
        for (int i = 0; i < testsSize; i++)
        {
            Test tempTest;
            tempTest.ReadForCategory(in);
            tests.push_back(tempTest);
        }
        in.close();
        return true;
    }

};
#pragma endregion

class Statisctics
{
    vector<TestResult>results;
public:
    void AddResult(TestResult result)
    {
        results.push_back(result);
    }

    void ShowAllResults()
    {
        for (int i = 0; i < results.size(); i++)
        {
            results[i].ShowResult();
        }
    }

    void ShowByCategory(string category)
    {
        for (int i = 0; i < results.size(); i++)
        {
            if (results[i].getCategory() == category)
                results[i].ShowResult();
        }
    }

    void ShowByTest(string category, string test)
    {
        for (int i = 0; i < results.size(); i++)
        {
            if (results[i].getCategory() == category && results[i].getTestName() == test)
                results[i].ShowResult();
        }
    }

    void ShowByUser(string user)
    {
        for (int i = 0; i < results.size(); i++)
        {
            if (results[i].getUserName() == user)
                results[i].ShowResult();
        }
    }
    bool ShowByUserAndTest(string user, string category, string test)
    {
        bool found = false;
        for (int i = 0; i < results.size(); i++)
        {
            if (results[i].getUserName() == user && results[i].getCategory() == category && results[i].getTestName() == test)
            {
                results[i].ShowResult();
                found = true;
            }
        }
        return found;
    }
    void Save()
    {
        ofstream out("Result.txt");
        out << results.size() << endl;
        for (int i = 0; i < results.size(); i++)
        {
            results[i].Save(out);
        }
        out.close();
    }
    void Read()
    {
        results.clear();
        ifstream in("Result.txt");
        if (!in.is_open())return;
        int resultsSize;
        in >> resultsSize;
        in.ignore();
        for (int i = 0; i < resultsSize; i++)
        {
            TestResult temp;
            temp.Read(in);
            results.push_back(temp);
        }
        in.close();
    }
};
Statisctics statisctics;

#pragma region UserClasses
class User
{
protected:

    string login;
    string password;

public:
    User() :login("NONE"), password("NONE") {}
    User(string login, string password) : login(login), password(password) {}

    string getLogin()const { return login; }
    string getPassword()const { return password; }

    void setLogin(string newLogin) { login = newLogin; }
    void setPassword(string newPassword) { password = newPassword; }

    void setNewLogin()
    {
        cout << "Enter a new Login : "; cin >> login;
    }
    void setNewPassword()
    {
        cout << "Enter a new password : "; cin >> password;
    }

    void Register()
    {
        cout << "Enter login : "; cin >> login;
        cout << "Enter password : "; cin >> password;
    }

    bool Login()const
    {
        string checkLogin, checkPassword;
        cout << "Enter login : "; cin >> checkLogin;
        cout << "Enter password : "; cin >> checkPassword;
        if (login == checkLogin && password == checkPassword)
        {
            cout << "Logged in!";
            return true;
        }
        else
        {
            cout << "Didn't log in!";
            return false;
        }
    }
};
class Guest : public User
{
    PIB pib;
    string homeAddress;
    int phoneNumber;
    vector<TestResult> results;

    bool firstTimeInSystem;

public:
    Guest() :pib({ "NONE","NONE","NONE" }), homeAddress("NONE"), phoneNumber(0), firstTimeInSystem(true), User() {}
    Guest(string login, string password, PIB pib, string address, int phone) :
        pib(pib), homeAddress(address), phoneNumber(phone), firstTimeInSystem(true), User(login, password) {
    }

    void setNewPIB()
    {
        cout << "Enter a new First name : "; cin >> pib.firstName;
        cout << "Enter a new Last name : "; cin >> pib.lastName;
        cout << "Enter a new Middle name : "; cin >> pib.middleName;
    }

    void setNewAddress()
    {
        cout << "Enter a new home address : "; cin >> homeAddress;
    }

    void setNewPhone()
    {
        while (true)
        {
            cout << "Enter a new phone number : "; cin >> phoneNumber;
            if (cin.fail())
            {
                system("cls");
                cout << "Enter numbers!" << endl;
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }
            break;
        }
    }

    int getResultsSize() { return (int)results.size(); }
    TestResult& getResult(int index) { return results[index]; }

    void Registration()
    {
        if (firstTimeInSystem)
        {
            Register();

            cout << "Enter First name : "; cin >> pib.firstName;
            cout << "Enter Last name : "; cin >> pib.lastName;
            cout << "Enter Middle name : "; cin >> pib.middleName;

            cout << "Enter home address : "; cin >> homeAddress;

            while (true)
            {
                cout << "Enter phone number : "; cin >> phoneNumber;
                if (cin.fail())
                {
                    system("cls");
                    cout << "Enter numbers!" << endl;
                    cin.clear();
                    cin.ignore(100, '\n');
                    continue;
                }
                break;
            }
            firstTimeInSystem = false;
        }
        else
        {
            Register();
        }
    }
    void Show()
    {   
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Username     | " << login << endl;
        cout << "Password     | " << password << endl;
        cout << "-------------" << "+" << "-----------------------------------------------------" << endl;
        cout << "PIB          | " << pib.firstName << " " << pib.lastName << " " << pib.middleName << endl;
        cout << "Home address | " << homeAddress << endl;
        cout << "Phone number | " << "+" << phoneNumber << endl;
        cout << "-------------------------------------------------------------------" << endl << endl;
    }

    void StartTest(Test& test, string categoryName)
    {

        if (test.getQuestionSize() == 0)
        {
            cout << "Test is empty!" << endl;
            return;
        }

        TestResult tempResult = test.StartTest(login, categoryName);

        results.push_back(tempResult);
        statisctics.AddResult(tempResult);
        statisctics.Save();
    }
    void ShowTestResult(TestResult& result)
    {
        result.ShowResult();
    }

    void Save(ofstream& out)
    {
        out << login << endl;
        out << password << endl;
        out << pib.firstName << endl;
        out << pib.lastName << endl;
        out << pib.middleName << endl;
        out << homeAddress << endl;
        out << phoneNumber << endl;
    }
    void Read(ifstream& in)
    {
        in >> login;
        in >> password;
        in >> pib.firstName;
        in >> pib.lastName;
        in >> pib.middleName;
        in >> homeAddress;
        in >> phoneNumber;
    }
};
class Admin : public User
{
public:
    Admin() :User() {}
    Admin(string login, string password) :User(login, password) {}

    void Save()
    {
        ofstream out("Admin.txt");
        out << login << endl;
        out << password << endl;
        out.close();
    }
    void Load()
    {
        ifstream in("Admin.txt");
        if (!in.is_open())return;
        getline(in, login);
        getline(in, password);
        in.close();
    }
};
#pragma endregion

class System
{
    list<Guest> guests;
    vector<Category> categories;
    Admin admin;
    Guest guest;

public:
#pragma region CreateSystem
    void SaveGuests()
    {
        ofstream out("Guests.txt");
        out << guests.size() << endl;
        for (auto it = guests.begin(); it != guests.end(); it++)
        {
            it->Save(out);
        }
        out.close();
    }
    void ReadGuests()
    {
        guests.clear();
        int guestCount;
        ifstream in("Guests.txt");
        if (!in.is_open())return;
        in >> guestCount;
        in.ignore();
        for (int i = 0; i < guestCount; i++)
        {
            Guest tempGuest;
            tempGuest.Read(in);
            guests.push_back(tempGuest);
        }
        in.close();
    }
    void SaveCategories()
    {
        ofstream out("Categories.txt");
        out << categories.size() << endl;
        for (int i = 0; i < categories.size(); i++)
        {
            categories[i].SaveSystem(out);
        }
        out.close();
    }
    void ReadCategories()
    {
        categories.clear();
        int categoriesSize;
        ifstream in("Categories.txt");
        if (!in.is_open())return;
        in >> categoriesSize;
        in.ignore();
        for (int i = 0; i < categoriesSize; i++)
        {
            Category tempCategory;
            tempCategory.ReadSystem(in);
            categories.push_back(tempCategory);
        }
        in.close();
    }
    void TestsInitializer()
    {
        Category programming("Programming");

        Test procedural("ProceduralProgramming");

        procedural.AddQuestion("What is a function?");
        procedural.AddAnswer(0, "Variable");
        procedural.AddAnswer(0, "A named block of code");
        procedural.AddAnswer(0, "Data type");
        procedural.setCorrectAnswer(0, 1);

        procedural.AddQuestion("Which keyword is used to return a value from a function?");
        procedural.AddAnswer(1, "break");
        procedural.AddAnswer(1, "continue");
        procedural.AddAnswer(1, "return");
        procedural.setCorrectAnswer(1, 2);

        procedural.AddQuestion("Which loop is executed at least once?");
        procedural.AddAnswer(2, "do-while");
        procedural.AddAnswer(2, "while");
        procedural.AddAnswer(2, "for");
        procedural.setCorrectAnswer(2, 0);

        procedural.AddQuestion("What is an array?");
        procedural.AddAnswer(3, "A function");
        procedural.AddAnswer(3, "A collection of elements of the same type");
        procedural.AddAnswer(3, "A loop");
        procedural.setCorrectAnswer(3, 1);

        procedural.AddQuestion("Which operator is used to compare two values for equality?");
        procedural.AddAnswer(4, "=");
        procedural.AddAnswer(4, "!=");
        procedural.AddAnswer(4, "==");
        procedural.setCorrectAnswer(4, 2);

        programming.AddTest(procedural);

        Test oop("OOP");

        oop.AddQuestion("What is a class in C++?");
        oop.AddAnswer(0, "A variable");
        oop.AddAnswer(0, "A template for creating objects");
        oop.AddAnswer(0, "A loop");
        oop.setCorrectAnswer(0, 1);

        oop.AddQuestion("Which access modifier allows access only inside a class?");
        oop.AddAnswer(1, "private");
        oop.AddAnswer(1, "public");
        oop.AddAnswer(1, "protected");
        oop.setCorrectAnswer(1, 0);

        oop.AddQuestion("What is an object?");
        oop.AddAnswer(2, "A function");
        oop.AddAnswer(2, "A data type");
        oop.AddAnswer(2, "An instance of a class");
        oop.setCorrectAnswer(2, 2);

        oop.AddQuestion("What is inheritance?");
        oop.AddAnswer(3, "Creating a loop");
        oop.AddAnswer(3, "Receiving properties and methods from another class");
        oop.AddAnswer(3, "Deleting an object");
        oop.setCorrectAnswer(3, 1);

        oop.AddQuestion("Which symbol is used to access class members through an object?");
        oop.AddAnswer(4, "->");
        oop.AddAnswer(4, "::");
        oop.AddAnswer(4, ".");
        oop.setCorrectAnswer(4, 2);

        programming.AddTest(oop);

        categories.push_back(programming);


        Category administration("Administration");

        Test windows("Windows");

        windows.AddQuestion("What is the purpose of Windows Control Panel?");
        windows.AddAnswer(0, "To configure system settings");
        windows.AddAnswer(0, "To write programs");
        windows.AddAnswer(0, "To create games");
        windows.setCorrectAnswer(0, 0);

        windows.AddQuestion("Which tool is used to manage running processes?");
        windows.AddAnswer(1, "Paint");
        windows.AddAnswer(1, "Task Manager");
        windows.AddAnswer(1, "Notepad");
        windows.setCorrectAnswer(1, 1);

        windows.AddQuestion("What is the purpose of Windows Update?");
        windows.AddAnswer(2, "To delete user files");
        windows.AddAnswer(2, "To change the desktop wallpaper");
        windows.AddAnswer(2, "To install system updates");
        windows.setCorrectAnswer(2, 2);

        windows.AddQuestion("Which file system is commonly used by modern Windows versions?");
        windows.AddAnswer(3, "NTFS");
        windows.AddAnswer(3, "FAT12");
        windows.AddAnswer(3, "EXT4");
        windows.setCorrectAnswer(3, 0);

        windows.AddQuestion("What is the purpose of Device Manager?");
        windows.AddAnswer(4, "To browse websites");
        windows.AddAnswer(4, "To manage hardware devices and their drivers");
        windows.AddAnswer(4, "To edit documents");
        windows.setCorrectAnswer(4, 1);

        administration.AddTest(windows);

        Test computer("ComputerComponents");

        computer.AddQuestion("Which component performs the main calculations of a computer?");
        computer.AddAnswer(0, "RAM");
        computer.AddAnswer(0, "Video card");
        computer.AddAnswer(0, "Processor");
        computer.setCorrectAnswer(0, 2);

        computer.AddQuestion("What is RAM used for?");
        computer.AddAnswer(1, "Temporary storage of data");
        computer.AddAnswer(1, "Permanent storage of files");
        computer.AddAnswer(1, "Cooling the processor");
        computer.setCorrectAnswer(1, 0);

        computer.AddQuestion("Which component is responsible for displaying images?");
        computer.AddAnswer(2, "Power supply");
        computer.AddAnswer(2, "Video card");
        computer.AddAnswer(2, "Hard drive");
        computer.setCorrectAnswer(2, 1);

        computer.AddQuestion("What is the motherboard used for?");
        computer.AddAnswer(3, "Storing files");
        computer.AddAnswer(3, "Displaying images");
        computer.AddAnswer(3, "Connecting computer components");
        computer.setCorrectAnswer(3, 2);

        computer.AddQuestion("Which component provides power to the computer?");
        computer.AddAnswer(4, "Power supply");
        computer.AddAnswer(4, "Processor");
        computer.AddAnswer(4, "RAM");
        computer.setCorrectAnswer(4, 0);

        administration.AddTest(computer);

        categories.push_back(administration);

    }
    System()
    {
        ifstream in("Categories.txt");
        if (in.is_open())
        {
            in.close();
            ReadCategories();
        }
        else
        {
            TestsInitializer();
            SaveCategories();
        }
        statisctics.Read();
        ReadGuests();
    }
#pragma endregion

#pragma region HelpFunctions
    int CheckChoice(int choice)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(100, '\n');
            throw exception("Not a number!");
        }
        return choice;
    }
    void ShowAllGuests()
    {
        system("cls");
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(22) << "All guests" << setw(8) << "|" << endl;
        cout << "+-----------------------------+" << endl << endl;
        for (auto it = guests.begin(); it != guests.end(); it++)
        {
            it->Show();
        }
    }
    void ShowAllCategories()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(23) << "All categories" << setw(7) << "|" << endl;
        cout << "+-----------------------------+" << endl << endl;
        for (int i = 0; i < categories.size(); i++)
        {
            cout << "Category - " << categories[i].getName() << endl << endl;
        }
        cout << endl;
    }
    int FindCategory()
    {
        if (categories.empty())
        {
            cout << "There are no available categories!" << endl;
            return -1;
        }

        string categoryName;

        while (true)
        {
            ShowAllCategories();

            cout << "Enter category's name : "; cin >> categoryName;

            for (int i = 0; i < categories.size(); i++)
            {
                if (categories[i].getName() == categoryName)
                    return i;
            }
            system("cls");
            cout << "Couldn't find such category" << endl;
        }
    }
#pragma endregion

#pragma region MenuFunctions
    void LoginSystem_T()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(21) << "Login system" << setw(9) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(24) << "Log in to account!" << endl << endl;

        cout << setw(5) << "[1]" << setw(20) << "Admin" << endl;
        cout << setw(5) << "[2]" << setw(20) << "Guest" << endl;
        cout << setw(5) << "[0]" << setw(26) << "Exit system" << endl;
    }

    void GuestLoginSystem_T()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(24) << "Guest login system" << setw(6) << "|" << endl;
        cout << "+-----------------------------+" << endl << endl;

        cout << setw(5) << "[1]" << setw(36) << "Login in to an account" << endl;
        cout << setw(5) << "[2]" << setw(36) << "Register a new account" << endl;
        cout << setw(5) << "[0]" << setw(30) << "Exit this system" << endl;
    }
    void GuestMainMenu_T(Guest& guest)
    {
        cout << setw(17) << "Welcome " << guest.getLogin() << "!" << endl;

        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(21) << "Guest system" << setw(9) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(28) << "What do you want to do?" << endl << endl;

        cout << setw(5) << "[1]" << setw(25) << "See results" << endl;
        cout << setw(5) << "[2]" << setw(26) << "Start a test" << endl;
        cout << setw(5) << "[0]" << setw(30) << "Exit this system" << endl;
    }

    void AdminMainMenu_T()
    {
        cout << setw(17) << "Welcome " << admin.getLogin() << "!" << endl;

        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(21) << "Admin system" << setw(9) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(28) << "What do you want to do?" << endl << endl;

        cout << setw(5) << "[1]" << setw(24) << "Guest menu" << endl;
        cout << setw(5) << "[2]" << setw(25) << "See results" << endl;
        cout << setw(5) << "[3]" << setw(23) << "Test menu" << endl;
        cout << setw(5) << "[4]" << setw(26) << "Change login" << endl;
        cout << setw(5) << "[5]" << setw(29) << "Change password" << endl;
        cout << setw(5) << "[0]" << setw(30) << "Exit this system" << endl;
    }
    void AdminGuestMenu_T()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(19) << "Guest menu" << setw(11) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(28) << "What do you want to do?" << endl << endl;

        cout << setw(5) << "[1]" << setw(32) << "Create a new guest" << endl;
        cout << setw(5) << "[2]" << setw(28) << "Delete a guest" << endl;
        cout << setw(5) << "[3]" << setw(26) << "Modify guest" << endl;
        cout << setw(5) << "[4]" << setw(29) << "Show all guests" << endl;
        cout << setw(5) << "[0]" << setw(23) << "Exit menu" << endl;
    }
    void AdminModifyGuest_T(list<Guest>::iterator it)
    {
        cout << "+-------------------+----------------" << endl;
        cout << "| " << "Modyfying guest   |" << setw(5) <<it->getLogin() << endl;
        cout << "+-------------------+----------------" << endl << endl;

        cout << setw(5) << "[1]" << setw(28) << "Change login" << endl;
        cout << setw(5) << "[2]" << setw(31) << "Change password" << endl;
        cout << setw(5) << "[3]" << setw(26) << "Change PIB" << endl;
        cout << setw(5) << "[4]" << setw(35) << "Change home address" << endl;
        cout << setw(5) << "[5]" << setw(35) << "Change phone number" << endl;
        cout << setw(5) << "[0]" << setw(30) << "Stop modyfying" << endl;
    }
    void AdminResultMenu_T()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(20) << "Result menu" << setw(10) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(28) << "What do you want to do?" << endl << endl;

        cout << setw(5) << "[1]" << setw(40) << "See results by category" << endl;
        cout << setw(5) << "[2]" << setw(36) << "See results by test" << endl;
        cout << setw(5) << "[3]" << setw(35) << "See user's results" << endl;
        cout << setw(5) << "[4]" << setw(29) << "Save to file" << endl;
        cout << setw(5) << "[0]" << setw(31) << "Exit this menu" << endl;
    }
    void AdminTestMenu_T()
    {
        cout << "+-----------------------------+" << endl;
        cout << "|" << setw(22) << "Test menu" << setw(8) << "|" << endl;
        cout << "+-----------------------------+" << endl;

        cout << setw(28) << "What do you want to do?" << endl << endl;

        cout << setw(5) << "[1]" << setw(35) << "Add a new category" << endl;
        cout << setw(5) << "[2]" << setw(34) << "Delete a category" << endl;
        cout << setw(5) << "[3]" << setw(31) << "Add a new test" << endl;
        cout << setw(5) << "[4]" << setw(34) << "Delete a new test" << endl;
        cout << setw(5) << "[5]" << setw(39) << "Add a question to test" << endl;
        cout << setw(5) << "[6]" << setw(59) << "Change correct/incorrect answers of a test" << endl;
        cout << setw(5) << "[7]" << setw(34) << "Export a category" << endl;
        cout << setw(5) << "[8]" << setw(34) << "Import a category" << endl;
        cout << setw(5) << "[9]" << setw(36) << "Show all categories" << endl;
        cout << setw(5) << "[0]" << setw(31) << "Exit this menu" << endl;
    }
#pragma endregion

#pragma region StartFunctions
    void Start()
    {
        ifstream in("Admin.txt");
        if (in.is_open())
        {
            in.close();
            admin.Load();
        }
        else
        {
            cout << setw(27) << "Admin initialization" << endl;
            admin.Register();
            admin.Save();
        }
        int choice = -1;
        system("cls");
        cout << setw(25) << "Welcome to system!" << endl;
        while (choice != 0)
        {
            LoginSystem_T();
            cout << setw(5) << "\nYour choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: cout << "Ending the system.." << endl; return;
            case 1: system("cls"); AdminLoginMenu(); break;
            case 2: system("cls"); GuestLoginMenu(); break;
            default: system("cls"); cout << "No such choice!" << endl; continue;
            }
        }
    }
#pragma endregion

#pragma region AdminFunctions
    void AdminLoginMenu()
    {
        string login, password;
        cout << "Trying to log in to admin" << endl;
        cout << "\nEnter login : "; cin >> login;
        cout << "Enter password : "; cin >> password;

        if (admin.getLogin() == login && admin.getPassword() == password)
        {
            system("cls");
            cout << "Successful login!" << endl;
            AdminMainMenu();
        }
        else
        {
            system("cls");
            cout << "Unsuccessful login.." << endl;
        }
    }

    void AdminMainMenu()
    {
        int choice = -1;
        while (choice != 0)
        {
            AdminMainMenu_T();
            cout << "\nEnter your choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending the system.." << endl; return;
            case 1: system("cls"); AdminGuestMenu(); break;
            case 2: system("cls"); AdminResultMenu(); break;
            case 3: system("cls"); AdminTestMenu(); break;
            case 4: system("cls"); admin.setNewLogin(); admin.Save(); break;
            case 5: system("cls"); admin.setNewPassword(); admin.Save(); break;
            default: system("cls"); cout << "No such choice!" << endl; continue;
            }
        }
    }

    void AdminGuestMenu()
    {
        int choice = -1;
        while (choice != 0)
        {
            AdminGuestMenu_T();
            cout << "\nEnter your choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending the menu.." << endl; return;
            case 1:
            {
                system("cls");
                bool isLoginFree = true;
                Guest newGuest;
                cout << "Creating a new account" << endl << endl;
                newGuest.Registration();
                while (isLoginFree)
                {
                    isLoginFree = false;

                    for (auto it = guests.begin(); it != guests.end(); it++)
                    {
                        if (it->getLogin() == newGuest.getLogin())
                        {
                            cout << "There's already such guest. Type in a new login";
                            newGuest.setNewLogin();
                            isLoginFree = true;
                            break;
                        }
                    }
                }

                guests.push_back(newGuest);
                SaveGuests();
                system("cls");
                cout << "Successfully created a new guest!" << endl;
                break;
            }
            case 2:
            {
                system("cls");
                string guestName;
                int choice_2 = -1;
                bool foundGuest = false;
                auto it = guests.begin();

                while (choice_2 != 2)
                {
                    cout << "Do you want to delete guests?" << endl << endl;
                    cout << setw(5) << "[1]" << setw(15) << "Yes" << endl;
                    cout << setw(5) << "[2]" << setw(14) << "No" << endl;
                    cout << setw(5) << "[3]" << setw(23) << "Show guests" << endl;
                    cout << "\nEnter your choice : "; cin >> choice_2;
                    CheckChoice(choice_2);
                    switch (choice_2)
                    {
                    case 1:
                    {
                        cout << "\nEnter which guest you want to delete(Enter guest's name) : "; cin >> guestName;
                        foundGuest = false;
                        for (it = guests.begin(); it != guests.end(); it++)
                        {
                            if (it->getLogin() == guestName)
                            {
                                foundGuest = true;
                                break;
                            }

                        }
                        if (foundGuest)
                        {
                            guests.erase(it);
                            SaveGuests();
                            system("cls");
                            cout << "Successful deletion!" << endl;
                        }
                        else
                        {
                            system("cls");
                            cout << "No such guest" << endl;
                        }
                        break;
                    }
                    case 2: system("cls"); break;
                    case 3: ShowAllGuests(); break;
                    default: system("cls"); cout << "No such choice!" << endl; continue;
                    }
                }
                break;
            }
            case 3: system("cls"); AdminModifyGuestMenu(); break;
            case 4: ShowAllGuests(); break;
            default: system("cls"); cout << "No such choice!" << endl; continue;
            }
        }
    }
    void AdminModifyGuestMenu()
    {
        string guestName;
        int choice = -1;
        bool foundGuest = false;
        while (choice != 0)
        {
            cout << "Which guest do you want to modify?" << endl;
            cout << "\nEnter guest's name : "; cin >> guestName;
            foundGuest = false;
            auto it = guests.begin();

            for (it; it != guests.end(); it++)
            {
                if (it->getLogin() == guestName)
                {
                    foundGuest = true;
                    break;
                }
            }
            if (!foundGuest)
            {
                system("cls");
                cout << "No such guest found. Try again?" << endl << endl;
                cout << setw(5) << "[1]" << setw(15) << "Yes" << endl;
                cout << setw(5) << "[2]" << setw(14) << "No" << endl;
                cout << "\nEnter your choice : "; cin >> choice;
                CheckChoice(choice);
                if (choice == 1)
                    continue;
                else
                {
                    system("cls"); cout << "Back to menu" << endl; return;
                }
            }
            system("cls");
            choice = -1;

            while (choice != 0)
            {
                AdminModifyGuest_T(it);
                cout << "\nEnter your choice : "; cin >> choice;
                CheckChoice(choice);
                switch (choice)
                {
                case 0: system("cls"); cout << "Ending the modify guest menu.." << endl; break;
                case 1:
                {
                    system("cls");
                    string newLogin;
                    bool isLoginFree = false;
                    while (!isLoginFree)
                    {
                        isLoginFree = true;

                        cout << "Enter new login : "; cin >> newLogin;

                        for (auto guestIt = guests.begin(); guestIt != guests.end(); guestIt++)
                        {
                            if (guestIt != it && guestIt->getLogin() == newLogin)
                            {
                                isLoginFree = false;
                                system("cls");
                                cout << "There's already such user. Type in a new login" << endl;
                                break;
                            }
                        }
                    }
                    it->setLogin(newLogin);
                    SaveGuests();
                    break;
                }
                case 2: system("cls"); it->setNewPassword(); SaveGuests(); break;
                case 3: system("cls"); it->setNewPIB(); SaveGuests(); break;
                case 4: system("cls"); it->setNewAddress(); SaveGuests(); break;
                case 5: system("cls"); it->setNewPhone(); SaveGuests(); break;
                default: system("cls"); cout << "No such choice!" << endl; break;
                }
            }
        }
    }
    void AdminResultMenu()
    {
        int choice = -1;
        while (choice != 0)
        {
            AdminResultMenu_T();
            cout << "\nEnter your choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending the result menu" << endl; return;
            case 1:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                cout << endl;
                system("cls");
                statisctics.ShowByCategory(categories[categoryIndex].getName());
                break;
            }
            case 2:
            {
                system("cls");
                string testName;
                bool foundTest = false;

                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                if (categories[categoryIndex].getTestSize() == 0)
                {
                    system("cls");
                    cout << "Category has no tests!" << endl;
                    break;
                }
                while (!foundTest)
                {
                    cout << "\nTest from category " << categories[categoryIndex].getName() << endl << endl;
                    categories[categoryIndex].ShowTests();
                    cout << "Enter test's name : "; cin >> testName;
                    for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                    {
                        if (categories[categoryIndex].getTest(i).getName() == testName)
                        {
                            foundTest = true;
                            break;
                        }
                    }
                    if (!foundTest)
                    {
                        system("cls");
                        cout << "Couldn't find such test" << endl;
                    }         
                }
                system("cls");
                statisctics.ShowByTest(categories[categoryIndex].getName(), testName);
                break;
            }
            case 3:
            {
                string userName;
                bool foundUser = false;

                while (!foundUser)
                {
                    ShowAllGuests();
                    cout << "Enter user's name : "; cin >> userName;
                    for (auto it = guests.begin(); it != guests.end(); it++)
                    {
                        if (it->getLogin() == userName)
                        {
                            foundUser = true;
                            break;
                        }
                    }
                    if (!foundUser)
                    {      
                        system("cls");
                        cout << "Couldn't find such user" << endl;
                    }    
                }
                system("cls");
                statisctics.ShowByUser(userName);
                break;
            }
            case 4: system("cls"); cout << "Saving to file.." << endl; statisctics.Save(); break;
            default: system("cls"); cout << "No such choice!" << endl; break;
            }
        }
    }
    void AdminTestMenu()
    {
        int choice = -1;
        while (choice != 0)
        {
            AdminTestMenu_T();
            cout << "\nEnter your choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending the test menu" << endl; return;
            case 1:
            {
                system("cls");
                string newCategory;
                bool isCategoryFree = false;
                while (!isCategoryFree)
                {
                    ShowAllCategories();

                    isCategoryFree = true;

                    cout << "Enter new category : "; cin >> newCategory;

                    for (int i = 0; i < categories.size(); i++)
                    {
                        if (categories[i].getName() == newCategory)
                        {
                            isCategoryFree = false;
                            system("cls");
                            cout << "There's already such category. Type in a new category" << endl;
                            break;
                        }
                    }
                }
                system("cls");
                Category tempCategory(newCategory);
                categories.push_back(tempCategory);
                SaveCategories();
                break;
            }
            case 2:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                categories.erase(categories.begin() + categoryIndex);
                SaveCategories();
                system("cls");
                cout << "Successful deletion" << endl;
                break;
            }
            case 3:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                string newTest;
                bool isTestFree = false;

                while (!isTestFree)
                {
                    isTestFree = true;
                    cout << "Tests from category " << categories[categoryIndex].getName() << endl << endl;
                    categories[categoryIndex].ShowTests();
                    cout << "Enter a new test name : "; cin >> newTest;

                    for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                    {
                        if (categories[categoryIndex].getTest(i).getName() == newTest)
                        {
                            isTestFree = false;
                            system("cls");
                            cout << "There's already such test. Type in a new test name" << endl;
                            break;
                        }
                    }
                }
                Test tempTest(newTest);
                categories[categoryIndex].AddTest(tempTest);
                SaveCategories();
                system("cls");
                cout << "Added a new test to a category " << categories[categoryIndex].getName() << "!" << endl;
                break;
            }
            case 4:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                string testName;
                bool foundTest = false;

                if (categories[categoryIndex].getTestSize() == 0)
                {
                    cout << "Category is empty!" << endl;
                    break;
                }

                while (!foundTest)
                {
                    cout << "Tests from category " << categories[categoryIndex].getName() << endl << endl;
                    categories[categoryIndex].ShowTests();

                    cout << "Enter a test's name to delete : "; cin >> testName;

                    for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                    {
                        if (categories[categoryIndex].getTest(i).getName() == testName)
                        {
                            foundTest = true;
                            categories[categoryIndex].DeleteTest(testName);
                            SaveCategories();
                            system("cls");
                            cout << "Successful deletion!" << endl;
                            break;
                        }
                    }
                    if (!foundTest)
                    {
                        system("cls");
                        cout << "Couldn't find such test" << endl;
                    }
                }
                break;
            }
            case 5:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                if (categories[categoryIndex].getTestSize() == 0)
                {
                    cout << "Category has no tests!" << endl;
                    break;
                }

                string testName;
                int testIndex = -1;
                bool foundTest = false;

                while (!foundTest)
                {
                    categories[categoryIndex].ShowTests();

                    cout << "Enter test name : "; cin >> testName;

                    for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                    {
                        if (categories[categoryIndex].getTest(i).getName() == testName)
                        {
                            testIndex = i;
                            foundTest = true;
                            break;
                        }
                    }
                    if (!foundTest)
                        cout << "Couldn't find such test" << endl;
                }

                Test& test = categories[categoryIndex].getTest(testIndex);

                system("cls");
                string question;
                cout << "Enter question : "; cin >> question;

                test.AddQuestion(question);

                int questionIndex = test.getQuestionSize() - 1;

                int answerCount;
                do
                {
                    cout << "Enter how many answers you want : "; cin >> answerCount;
                    CheckChoice(answerCount);
                    if (answerCount <= 0)
                        cout << "Write atleast one answer!" << endl;

                } while (answerCount <= 0);

                for (int i = 0; i < answerCount; i++)
                {
                    string answer;
                    cout << "Enter " << i + 1 << " Answer : "; cin >> answer;

                    test.AddAnswer(questionIndex, answer);
                }
                int correctAnswer;
                while (true)
                {
                    cout << "Enter number of correct answer : "; cin >> correctAnswer;
                    CheckChoice(correctAnswer);
                    if (correctAnswer >= 1 && correctAnswer <= answerCount)
                        break;
                    cout << "No such answer choice!" << endl;
                }

                test.setCorrectAnswer(questionIndex, correctAnswer - 1);
                SaveCategories();
                system("cls");
                cout << "Added a new question to test " << test.getName() << " ! " << endl;
                break;
            }
            case 6:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                if (categories[categoryIndex].getTestSize() == 0)
                {
                    system("cls");
                    cout << "Category has no tests!" << endl;
                    break;
                }

                string testName;
                int testIndex = -1;
                bool foundTest = false;

                while (!foundTest)
                {
                    
                    categories[categoryIndex].ShowTests();

                    cout << "Enter test name : "; cin >> testName;

                    for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                    {
                        if (categories[categoryIndex].getTest(i).getName() == testName)
                        {
                            testIndex = i;
                            foundTest = true;
                            break;
                        }
                    }
                    if (!foundTest)
                    {
                        system("cls");
                        cout << "Couldn't find such test" << endl;
                    }                  
                }

                Test& test = categories[categoryIndex].getTest(testIndex);
                if (test.getQuestionSize() == 0)
                {
                    cout << "Test has no questions!" << endl;
                    break;
                }
                test.ShowQuestions();

                int questionIndex;

                while (true)
                {
                    cout << "Enter question number : "; cin >> questionIndex;
                    CheckChoice(questionIndex);
                    questionIndex--;

                    if (questionIndex >= 0 && questionIndex < test.getQuestionSize())
                        break;
                    cout << "No such question number!" << endl;
                }
                test.ShowQuestionAnswers(questionIndex);

                int correctAnswer;
                while (true)
                {
                    cout << "Enter new correct answer number : "; cin >> correctAnswer;
                    CheckChoice(correctAnswer);
                    correctAnswer--;

                    if (correctAnswer >= 0 && correctAnswer < test.getQuestion(questionIndex).getAnswersSize())
                        break;
                    cout << "No such correct answer number!" << endl;
                }

                test.setCorrectAnswer(questionIndex, correctAnswer);
                SaveCategories();
                system("cls");
                cout << "Set a new correct answer" << endl;
                break;
            }
            case 7:
            {
                system("cls");
                int categoryIndex = FindCategory();
                if (categoryIndex == -1)
                    break;

                categories[categoryIndex].Save();
                system("cls");
                cout << "Successfully saved category " << categories[categoryIndex].getName() << "!" << endl;
                break;
            }
            case 8:
            {
                system("cls");
                Category tempCategory;
                if (!tempCategory.Read())
                {
                    cout << "Problems opening file" << endl;
                    break;
                }

                bool categoryExist = false;
                for (int i = 0; i < categories.size(); i++)
                {
                    if (categories[i].getName() == tempCategory.getName())
                    {
                        categoryExist = true;
                        break;
                    }
                }
                if (categoryExist)
                {
                    cout << "There's already such category! Category won't be imported!" << endl;
                }
                else
                {
                    categories.push_back(tempCategory);
                    SaveCategories();
                    cout << "Successfully imported category " << tempCategory.getName() << "!" << endl;
                }
                break;
            }
            case 9: system("cls"); ShowAllCategories(); break;
            default: system("cls"); cout << "No such choice!" << endl; break;
            }
        }
    }
#pragma endregion

#pragma region GuestFunctions
    void GuestLoginMenu()
    {
        int choice = -1;
        bool foundUser_1 = false;
        while (true)
        {
            GuestLoginSystem_T();
            cout << "\nYour choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending guest login menu" << endl; break;
            case 1:
            {
                system("cls");
                string login_1, password_1;
                foundUser_1 = false;
                auto it = guests.begin();

                cout << "Enter login : "; cin >> login_1;
                cout << "Enter password : "; cin >> password_1;

                for (it; it != guests.end(); it++)
                {
                    if (it->getLogin() == login_1 && it->getPassword() == password_1)
                    {
                        foundUser_1 = true;
                        break;
                    }
                }
                if (foundUser_1)
                {
                    system("cls");
                    cout << "Successful login!" << endl;
                    GuestMainMenu(*it);
                    break;
                }
                else
                {
                    system("cls");
                    cout << "No such user" << endl;
                }
                break;
            }
            case 2:
            {
                system("cls");
                bool isLoginFree = true;
                Guest newGuest;
                cout << "Registering a new account" << endl << endl;
                newGuest.Registration();
                while (isLoginFree)
                {
                    isLoginFree = false;

                    for (auto it = guests.begin(); it != guests.end(); it++)
                    {
                        if (it->getLogin() == newGuest.getLogin())
                        {
                            system("cls");
                            cout << "There's already such user. Type in a new login!" << endl;
                            newGuest.setNewLogin();
                            isLoginFree = true;
                            break;
                        }
                    }
                }

                guests.push_back(newGuest);
                cout << "Successful registration!" << endl;
                SaveGuests();
                continue;
            }
            default: system("cls"); cout << "No such choice!" << endl; continue;
            }
            break;
        }
    }

    void GuestMainMenu(Guest& guest)
    {
        int choice = -1;
        while (choice != 0)
        {
            GuestMainMenu_T(guest);
            cout << "\nEnter your choice : "; cin >> choice;
            CheckChoice(choice);
            switch (choice)
            {
            case 0: system("cls"); cout << "Ending the system.." << endl; return;
            case 1:
            case 2:
            {
                if (categories.empty())
                {
                    cout << "No categories available!" << endl;
                    break;
                }
                system("cls");
                bool seeResults;
                if (choice == 1)
                    seeResults = true;
                else
                    seeResults = false;

                string categoryName;
                bool foundCategory = false;
                int categoryIndex = 0;
                while (!foundCategory)
                {
                    cout << setw(24) << "Choose a category!" << endl;
                    ShowAllCategories();
                    cout << "Type in category's name : "; cin >> categoryName;
                    for (int i = 0; i < categories.size(); i++)
                    {
                        if (categories[i].getName() == categoryName)
                        {
                            foundCategory = true;
                            categoryIndex = i;
                            break;
                        }
                    }
                    if (!foundCategory)
                    {
                        system("cls");
                        cout << "Couldn't find such category. Try again" << endl;
                    }
                        
                }
                GuestTestMenu(guest, seeResults, categoryIndex);
                break;
            }
            default: system("cls"); cout << "No such choice!" << endl; continue;
            }
        }
    }

    void GuestTestMenu(Guest& guest, bool seeResults, int categoryIndex)
    {
        if (categories[categoryIndex].getTestSize() == 0)
        {
            cout << "Category is empty!" << endl;
            return;
        }
        if (!seeResults)
        {
            string testName;
            bool foundTest = false;
            Test* tempTest = nullptr;
            while (!foundTest)
            {
                cout << "Tests from category " << categories[categoryIndex].getName() << endl << endl;
                categories[categoryIndex].ShowTests();

                cout << "Which test do you want to take?" << endl;
                cout << "Enter test's name : "; cin >> testName;
                for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                {
                    if (categories[categoryIndex].getTest(i).getName() == testName)
                    {
                        foundTest = true;
                        tempTest = &categories[categoryIndex].getTest(i);
                        break;
                    }
                }
                if (!foundTest)
                {
                    system("cls");
                    cout << "No such test found. Try again" << endl;
                }
                    
            }
            guest.StartTest(*tempTest, categories[categoryIndex].getName());
        }
        else
        {
            string testName;
            bool foundTest = false;
            bool foundResult = false;
            while (!foundResult)
            {
                system("cls");
                foundTest = false;

                cout << "Tests from category " << categories[categoryIndex].getName() << endl << endl;
                categories[categoryIndex].ShowTests();

                cout << "Which test do you want to see results from?" << endl;
                cout << "Enter test's name : "; cin >> testName;
                for (int i = 0; i < categories[categoryIndex].getTestSize(); i++)
                {
                    if (categories[categoryIndex].getTest(i).getName() == testName)
                    {
                        foundTest = true;
                        break;
                    }
                }
                if (foundTest)
                {
                    system("cls");
                    foundResult = statisctics.ShowByUserAndTest(guest.getLogin(), categories[categoryIndex].getName(), testName);
                    cout << "Press any key to continue.." << endl;
                    _getch();
                    system("cls");
                }
                if (!foundResult)
                {
                    system("cls");
                    int choice;
                    cout << "No such test found. Try again?\n1 - Continue\n2 - End\nEnter your choice : "; cin >> choice;
                    CheckChoice(choice);
                    switch (choice)
                    {
                    case 1: continue;
                    case 2: system("cls"); foundResult = true; break;
                    default: cout << "No such choice!" << endl; break;
                    }
                }
            }
        }
    }
#pragma endregion
};

int main()
{
    try
    {
        System system;
        system.Start();
    }
    catch (exception ex)
    {
        cout << ex.what() << endl;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
    }
}