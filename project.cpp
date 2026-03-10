#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;

class user_data
{
public:
    int id;
    string name;
    string password;
    char status;
    user_data()
    {
        int id = 0;
        string name = "";
        string password = "";
        char status = 'r';
    }
};

class UtilityFunctions
{
public:
    static int generateRandom(int x)
    {
        return rand() % x + 1;
    }
    static void displayFile(string path)
    {
        ifstream file(path);
        if (!file.is_open())
        {
            cout << "\nERROR:File " << path << " corrupted or does not exist\n";
        }
        else
        {
            string line;
            while (getline(file, line))
            {
                cout << line << endl;
            }
        }
    }
    static int optimal_ID()
    {
        int count = 0, ID;
        ifstream vacant("ID/vacantIDs.txt");
        if (!vacant.is_open())
        {
            cout << "ERROR:Can't open vac_ID file\n";
            return -1;
        }
        while (count != 1 && vacant >> ID)
        {
            count++;
        }
        if (count == 0)
        {
            vacant.close();
            ifstream inFile("ID/lastusedID.txt");
            if (!inFile.is_open())
            {
                cout << "ERROR:Can't open last_ID file\n";
                return -1;
            }
            inFile >> ID;
            inFile.close();
            ID++;
            ofstream outFile("ID/lastusedID.txt", ios::trunc);
            outFile << ID;
            outFile.close();
        }
        else
        {
            int n;
            ofstream outFile("ID/temp.txt");
            while (vacant >> n)
            {
                outFile << n << endl;
            }
            vacant.close();
            outFile.close();
            remove("ID/vacantIDs.txt");
            (void)rename("ID/temp.txt", "ID/vacantIDs.txt");
        }
        return ID;
    }
    static bool isValidUsername(const string &username)
    {
        if (username.length() < 4)
        {
            return false;
        }
        int count = 0;
        for (char ch : username)
        {
            if (ch == ' ')
            {
                count++;
                if (count == 2)
                    return false;
            }
        }
        return true;
    }
    static bool isValidPassword(const string &password)
    {
        if (password.length() < 8)
        {
            return false;
        }
        for (char ch : password)
        {
            if (ch == ' ')
            {
                return false;
            }
        }
        return true;
    }
    static void add_user(char status)
    {
        user_data u;
        cin.ignore();
        do
        {
            cout << "Enter Name: ";
            getline(cin, u.name);
            if (!UtilityFunctions::isValidUsername(u.name))
            {
                cout << "Invalid username.Please Try again!\n";
            }
        } while (!UtilityFunctions::isValidUsername(u.name));
        do
        {
            cout << "Enter password: ";
            cin >> u.password;
            if (!UtilityFunctions::isValidPassword(u.password))
            {
                cout << "Password is invalid,Please Try again.Password must be atleast 8 characters and no spaces!\n";
            }
        } while (!UtilityFunctions::isValidPassword(u.password));
        u.status = status;
        u.id = UtilityFunctions::optimal_ID();
        ofstream outFile("database.txt", ios::app);
        outFile << u.id << "," << u.password << "," << u.name << "," << u.status << endl;
        outFile.close();
        string path = "Profiles/" + to_string(u.id) + ".txt";
        ofstream profile(path);
        for (int i = 0; i < 5; i++)
            profile << 0 << "\n";
        profile.close();
        cout << "User signed up successfully!\n";
        cout << "Login ID is: " << u.id << "Remember this ID.Because it will be required to login." << endl;
        system("pause");
        system("CLS");
    }
    static user_data *login()
    {
        int ID;
        string password;
        user_data *user_ptr = new user_data;
        UtilityFunctions::displayFile("AllMenu/login.txt");
        cout << "                           Enter ID:";
        cin >> ID;
        if (ID == 0)
        {
            system("CLS");
            user_ptr->status = 'r';
            return user_ptr;
        }
        else
            cout << "                           Enter Password:";
        cin >> password;
        if (!UtilityFunctions::isValidPassword(password))
        {
            cout << "ERROR:Password is invalid.\n";
            Sleep(1000);
            system("CLS");
            user_ptr->status = 'r';
            return user_ptr;
        }
        string storedPassword, username, status, line;
        int storedId;
        ifstream inFile("database.txt");
        if (!inFile.is_open())
        {
            cout << "ERROR:Can't access database\n";
            exit(-1);
        }
        while (getline(inFile, line))
        {
            size_t pos = line.find(',');
            if (pos != string::npos)
            {
                string idStr = line.substr(0, pos);
                storedId = stoi(idStr);
                if (ID == storedId)
                {
                    line = line.substr(pos + 1);
                    pos = line.find(',');
                    if (pos != string::npos)
                    {
                        storedPassword = line.substr(0, pos);

                        if (password == storedPassword)
                        {
                            line = line.substr(pos + 1);
                            pos = line.find(',');
                            if (pos != string::npos)
                            {
                                username = line.substr(0, pos);
                                char ch = line.back();
                                user_ptr->id = ID;
                                user_ptr->name = username;
                                user_ptr->password = password;
                                user_ptr->status = ch;
                                cout << "                           Logged in Successfully!!\n";
                                inFile.close();
                                Sleep(1000);
                                system("CLS");
                                return user_ptr;
                            }
                        }
                        else
                        {
                            cout << "                       Incorrect ID or Password.Please Try again!...\n";
                            Sleep(1000);
                            system("CLS");
                            user_ptr->status = 'r';
                            return user_ptr;
                        }
                    }
                }
            }
        }
        cout << "                       Incorrect ID or Password.Please Try again!...\n";
        Sleep(1000);
        system("CLS");
        user_ptr->status = 'r';
        return user_ptr;
    }
    static void remove_user(char status)
    {
        int ID;
        do
        {
            cout << "Enter ID: ";
            cin >> ID;
            if (ID < 1)
                cout << "Entered ID is invalid.Please try again!\n";
        } while (ID < 1);
        string line;
        ifstream inFile("database.txt");
        if (!inFile.is_open())
        {
            cout << "ERROR:Can't remove user\n";
            exit(-1);
        }
        ofstream outFile("temp.txt");
        string idstr;
        bool found = false;
        while (getline(inFile, line))
        {
            if (line.back() == status && found == false)
            {
                string temp = line;
                size_t pos = temp.find(',');
                idstr = temp.substr(0, pos);
                if (ID == stoi(idstr))
                {
                    found = true;
                    string path = "Profiles/" + idstr + ".txt";
                    const char *c_path = path.c_str();
                    remove(c_path);
                    string name;
                    if (status == '.')
                    {
                        name = "Requests/player_remove.txt";
                    }
                    else if (status == '*')
                    {
                        name = "Requests/admin_remove.txt";
                    }
                    ifstream request(name);
                    ofstream file("Requests/temp.txt");
                    int stored_id;
                    while (request >> stored_id)
                    {
                        if (stored_id != ID)
                            file << stored_id << endl;
                    }
                    request.close();
                    file.close();
                    c_path = name.c_str();
                    remove(c_path);
                    (void)rename("Requests/temp.txt", c_path);
                }
                else
                {
                    outFile << line << endl;
                }
            }
            else
            {
                outFile << line << endl;
            }
        }
        inFile.close();
        outFile.close();
        remove("database.txt");
        (void)rename("temp.txt", "database.txt");
        if (found)
        {
            cout << "User removed successfully!!\n";
            Sleep(1000);
            system("CLS");
        }
        else
        {
            cout << "ID not found or status is incorrect\n";
            Sleep(1000);
            system("CLS");
        }
    }
    static void view_users(char status)
    {
        string line, id, name;
        ifstream inFile("database.txt");
        if (!inFile.is_open())
        {
            cout << "ERROR:Can't remove user\n";
            exit(-1);
        }
        cout << "ID     Name\n";
        while (getline(inFile, line))
        {
            if (line.back() == status)
            {
                size_t pos = line.find(',');
                if (pos != string::npos)
                {
                    id = line.substr(0, pos);
                    line = line.substr(pos + 1);
                    pos = line.find(',');
                    if (pos != string::npos)
                    {
                        line = line.substr(pos + 1);
                        pos = line.find(',');
                        if (pos != string::npos)
                        {
                            name = line.substr(0, pos);
                        }
                    }
                }
                cout << id << "     " << name << endl;
            }
        }
        system("pause");
        system("CLS");
    }

    static void view_complaints()
    {
        cout << "Complaint No. "
             << "\t\t"
             << "Complaint(s)/Bug(s) \n";
        ifstream inFile("Requests/complaints.txt");
        string line;
        int n = 0;
        while (getline(inFile, line))
        {
            n++;
            cout << n << ")\t\t\t";
            cout << line << endl;
        }
        inFile.close();
        system("pause");
        system("CLS");
    }
};

class Menu
{
public:
    int welcome_player(string username)
    {
        return outputMenu("AllMenu/welcomeAll.txt", 7, "AllMenu/welcome_player.txt", username);
    }
    int welcome_admin(string username)
    {
        return outputMenu("AllMenu/welcomeAll.txt", 2, "AllMenu/welcome_admin.txt", username);
    }
    int welcome_supervisor(string username)
    {
        return outputMenu("AllMenu/welcomeAll.txt", 8, "AllMenu/supervisors_op.txt", username);
    }

    int admin_operations()
    {
        return outputMenu("AllMenu/admin_op.txt", 5, "-1");
    }

    int game_mode()
    {
        return outputMenu("AllMenu/game_modes.txt", 4, "-1");
    }
    int categories()
    {
        return outputMenu("AllMenu/categories.txt", 8, "-1");
    }
    int questionType()
    {
        return outputMenu("AllMenu/questiontype.txt", 4, "-1");
    }

private:
    bool confirm()
    {
        char ch;
        cout << "                                 Are you sure?(y/n):";
        cin >> ch;
        if (ch == 'y' || ch == 'Y')
            return 1;
        else
            return 0;
    }

    int outputMenu(string path, int end, string path2 = "", string username = "")
    {
        while (true)
        {
            UtilityFunctions::displayFile(path);
            if (path2 != "" && username != "")
            {
                cout << "                                           Welcome " << username << endl;
                UtilityFunctions::displayFile(path2);
            }
            int choice;
            cout << "                                 Enter your choice :";
            cin >> choice;
            if (choice == -1 && path2 == "-1")
            {
                system("CLS");
                return choice;
            }
            else if (0 <= choice && choice <= end)
            {
                system("CLS");
                return choice;
            }
            if (choice == 9)
            {
                if (confirm())
                    return choice;
            }
            else
            {
                cout << "                     Entered Input is Invalid.Please Try again!\n";
                Sleep(1000);
            }
            system("CLS");
        }
    }
};

class User
{
protected:
    user_data data;
    Menu menu;
    int choice;

public:
    User(user_data *ptr)
    {
        data = *ptr;
        choice = 0;
    }
};

bool _continue = true;

class Player : public User
{
public:
    int game_mode, category, question_type;
    Player(user_data *ptr) : User(ptr)
    {
        game_mode = 0;
        category = 0;
        question_type = 0;
    }
    void show()
    {
        choice = menu.welcome_player(data.name);
        int n;
        switch (choice)
        {
        case 0:
            break;
        case 1:
            n = play_game();
            if (n == -1)
                show();
            else
                break;
        case 2:
        {
            cout << "Your ID: " << data.id << "\t\t\t\t"
                 << " Name: " << data.name << endl;
            string path = "Profiles/" + to_string(data.id) + ".txt";
            cout << "\n                Personal Highscores\n";
            cout << "               ---------------------\n\n";
            view_scores(path, 1);
        }
            cout << "\n";
            system("pause");
            system("CLS");
            show();
            break;
        case 3:
            cout << "\n                     Highscores\n";
            cout << "                    ------------\n\n";
            view_scores("highscores.txt");
            cout << "\n";
            system("pause");
            system("CLS");
            show();
            break;
        case 4:
        {
            string new_name;
            do
            {
                cin.ignore();
                cout << "Enter new name: ";
                getline(cin, new_name);
                if (!UtilityFunctions::isValidUsername(new_name))
                {
                    cout << "Enter username is invalid.Please Try Again\n";
                }
            } while (!UtilityFunctions::isValidUsername(new_name));
            data.name = new_name;
            apply_changes();
            show();
        }
        break;
        case 5:
        {
            string new_pass;
            do
            {
                cin.ignore();
                cout << "Enter current password: ";
                getline(cin, new_pass);
                if (new_pass != data.password)
                {
                    cout << "Password is incorrect.Please Try again!\n";
                }
            } while (new_pass != data.password);
            do
            {
                cout << "Enter new password: ";
                getline(cin, new_pass);
                if (!UtilityFunctions::isValidPassword(new_pass))
                {
                    cout << "Entered new password is invalid.Please Try again!\n";
                }
            } while (!UtilityFunctions::isValidPassword(new_pass));
            data.password = new_pass;
            apply_changes();
            show();
        }
        break;
        case 6:
        {
            char complaint[71];
            cin.ignore();
            cout << "Enter complaint: ";
            cin.getline(complaint, 70);
            ofstream outFile("Requests/complaints.txt", ios::app);
            outFile << complaint << endl;
            outFile.close();
            int max;
            ifstream inFile("Requests/max.txt");
            if (inFile.is_open())
            {
                inFile >> max;
                inFile.close();
                ofstream outFile("Requests/max.txt", ios::trunc);
                outFile << ++max << endl;
                outFile.close();
            }
            cout << "Complaint registered successfully!\n";
            Sleep(1000);
            system("CLS");
            show();
        }
        break;
        case 7:
            if (already_requested())
            {
                char ch;
                cout << "You have already requested for account deletion.Your account will be deleted soon\n";
                cout << "Do you want to cancel your request?(y/n)?\n";
                cin >> ch;
                if (ch == 'y' || ch == 'Y')
                {
                    string name;
                    if (data.status == '.')
                    {
                        name = "Requests/player_remove.txt";
                    }
                    else if (data.status == '*')
                    {
                        name = "Requests/admin_remove.txt";
                    }
                    ifstream request(name);
                    ofstream file("Requests/temp.txt");
                    int stored_id;
                    while (request >> stored_id)
                    {
                        if (stored_id != data.id)
                            file << stored_id << endl;
                    }
                    request.close();
                    file.close();
                    const char *c_path = name.c_str();
                    remove(c_path);
                    (void)rename("Requests/temp.txt", c_path);
                    cout << "Your request has been removed Successfully!!\n";
                }
            }
            else
            {
                char ch;
                cout << "Are you sure?Your data will be deleted permanently(y/n)\n";
                cin >> ch;
                if (ch == 'Y' || ch == 'y')
                {
                    string name;
                    if (data.status == '.')
                    {
                        name = "Requests/player_remove.txt";
                    }
                    else if (data.status == '*')
                    {
                        name = "Requests/admin_remove.txt";
                    }
                    ofstream outFile(name, ios::app);
                    outFile << data.id << endl;
                    outFile.close();
                    cout << "Request submitted successfuly.Your account will be removed soon...\n";
                }
            }
            Sleep(1000);
            system("CLS");
            show();
            break;
        case 9:
            _continue = false;
            break;
        }
    }

private:
    int play_game()
    {
        int n;
    back1:
        n = menu.game_mode();
        if (n == 0 || n == -1)
            return n;
        else if (n == 4)
        {
            game_mode = 1;
            category = UtilityFunctions::generateRandom(7);
            question_type = UtilityFunctions::generateRandom(3);
            return n;
        }
        else if (n == 9)
        {
            _continue = false;
            game_mode = 0;
            return n;
        }
        game_mode = n;
    back2:
        n = menu.questionType();
        if (n == 0)
            return n;
        else if (n == -1)
        {
            system("CLS");
            goto back1;
        }
        else if (n == 4)
        {
            n = UtilityFunctions::generateRandom(3);
        }
        else if (n == 9)
        {
            _continue = false;
            game_mode = 0;
            return n;
        }
        question_type = n;
        if (game_mode == 3 && question_type == 3)
        {
            cout << "You can't play game with Fill in the blank questions vs Computer yet.So Try again!";
            Sleep(1000);
            system("CLS");
            goto back1;
        }
        n = menu.categories();
        if (n == 0)
            return n;
        else if (n == -1)
        {
            system("CLS");
            goto back2;
        }
        else if (n == 8)
        {
            n = UtilityFunctions::generateRandom(7);
        }
        else if (n == 9)
        {
            _continue = false;
            game_mode = 0;
            return n;
        }
        category = n;
        return n;
    }

    void view_scores(string path, int p = 0)
    {
        int score;
        ifstream inFile(path);
        if (!inFile.is_open())
        {
            cout << "Profile file not found\n";
        }
        else
        {
            inFile >> score;
            cout << "In Single Player Mode: " << score << endl;
            inFile >> score;
            cout << "In 2-Player Mode: " << score << endl;
            inFile >> score;
            cout << "In vs Computer Mode: " << score << endl;
            if (p != 0)
            {
                inFile >> score;
                cout << "\nIn 2-player and vs mode:\n\n";
                inFile >> score;
                cout << "Total Games Won: " << score << endl;
                inFile >> score;
                cout << "Total Games Lost: " << score << endl;
            }
            inFile.close();
        }
    }
    void apply_changes()
    {
        string line;
        ifstream inFile("database.txt");
        if (!inFile.is_open())
        {
            cout << "ERROR:Can't remove user\n";
            exit(-1);
        }
        ofstream outFile("temp.txt");
        string idstr;
        bool found = false;
        while (getline(inFile, line))
        {
            string temp = line;
            size_t pos = temp.find(',');
            idstr = temp.substr(0, pos);
            if (data.id == stoi(idstr))
            {
                outFile << data.id << "," << data.password << "," << data.name << "," << data.status << endl;
            }
            else
            {
                outFile << line << endl;
            }
        }
        inFile.close();
        outFile.close();
        remove("database.txt");
        (void)rename("temp.txt", "database.txt");
        cout << "Data updated successfully!!\n";
        Sleep(1000);
        system("CLS");
    }
    bool already_requested()
    {
        string name;
        int id;
        if (data.status == '.')
        {
            name = "Requests/player_remove.txt";
        }
        else if (data.status == '*')
        {
            name = "Requests/admin_remove.txt";
        }
        ifstream inFile(name);
        if (!inFile.is_open())
        {
            cout << "Error:Can't access deletion records\n";
        }
        while (inFile >> id)
        {
            if (data.id == id)
            {
                inFile.close();
                return true;
            }
        }
        inFile.close();
        return false;
    }
};

class Admin : public Player
{
public:
    Admin(user_data *ptr) : Player(ptr)
    {
        game_mode = 0;
        category = 0;
        question_type = 0;
    }
    void show()
    {
        choice = menu.welcome_admin(data.name);
        switch (choice)
        {
        case 1:
            admin_operations();
            break;
        case 2:
            Player::show();
            break;
        }
    }

private:
    void admin_operations()
    {
        choice = menu.admin_operations();
        switch (choice)
        {
        case -1:
            system("CLS");
            Sleep(1000);
            show();
            break;
        case 0:
            break;
        case 1:
            UtilityFunctions::add_user('.');
            admin_operations();
            break;
        case 2:
            UtilityFunctions::remove_user('.');
            admin_operations();
            break;
        case 3:
            UtilityFunctions::view_users('.');
            admin_operations();
            break;
        case 4:
            cout << "Player ID(s)\n";
            UtilityFunctions::displayFile("Requests/player_remove.txt");
            system("pause");
            system("CLS");
            admin_operations();
            break;
        case 5:
            UtilityFunctions::view_complaints();
            admin_operations();
            break;
        case 9:
            _continue = false;
            break;
        }
    }
};

class Supervisor : public User
{
public:
    Supervisor(user_data *ptr) : User(ptr) {}
    void show()
    {
        choice = menu.welcome_supervisor(data.name);
        switch (choice)
        {
        case 0:
            break;
        case 1:
            UtilityFunctions::add_user('*');
            show();
            break;
        case 2:
            UtilityFunctions::remove_user('*');
            show();
            break;
        case 3:
            change_status('.', '*');
            show();
            break;
        case 4:
            change_status('*', '.');
            show();
            break;
        case 5:
            UtilityFunctions::view_users('*');
            show();
            break;
        case 6:
            cout << "Admin ID(s)\n";
            UtilityFunctions::displayFile("Requests/admin_remove.txt");
            system("pause");
            Sleep(1000);
            system("CLS");
            show();
            break;
        case 7:
            UtilityFunctions::view_complaints();
            show();
            break;
        case 8:
        {
            int num;
            cout << "Enter complaint No.:";
            cin >> num;
            if (!verify_num(num))
            {
                cout << "Complaint No. is invalid.Please Try Again\n";
            }
            else
            {
                ofstream outFile("Requests/temp.txt");
                ifstream inFile("Requests/complaints.txt");
                string line;
                int n = 1;
                while (getline(inFile, line))
                {
                    if (n != num)
                        outFile << line << endl;
                    n++;
                }
                outFile.close();
                inFile.close();
                int max;
                ifstream File("Requests/max.txt");
                if (File.is_open())
                {
                    File >> max;
                    max = max - 1;
                    File.close();
                    ofstream File2("Requests/max.txt", ios::trunc);
                    File2 << max << endl;
                    File2.close();
                }
                remove("Requests/complaints.txt");
                (void)rename("Requests/temp.txt", "Requests/complaints.txt");
                cout << "Complaint removed successfully!\n";
            }
        }
            Sleep(1000);
            system("CLS");
            show();
            break;
        case 9:
            _continue = false;
            break;
        }
    }

private:
    bool verify_num(int n)
    {
        int max = 0;
        ifstream inFile("Requests/max.txt");
        if (inFile.is_open())
        {
            inFile >> max;
            inFile.close();
        }
        if (n > 0 && n <= max)
            return true;
        else
            return false;
    }
    void change_status(char org, char _new)
    {
        int ID;
        do
        {
            cout << "Enter ID: ";
            cin >> ID;
            if (ID < 1)
                cout << "Entered ID is invalid.Please try again!\n";
        } while (ID < 1);
        string line;
        ifstream inFile("database.txt");
        if (!inFile.is_open())
        {
            cout << "ERROR:Can't remove user\n";
            exit(-1);
        }
        ofstream outFile("temp.txt");
        string idstr;
        bool found = false;
        while (getline(inFile, line))
        {
            if (line.back() == org && found == false)
            {
                bool done = false;
                string temp = line;
                size_t pos = temp.find(',');
                if (pos != string::npos)
                {
                    idstr = temp.substr(0, pos);
                    if (ID == stoi(idstr))
                    {
                        found = true;
                        line.pop_back();
                        line.push_back(_new);
                        outFile << line << endl;
                        done = true;
                    }
                }
                if (done == false)
                {
                    outFile << line << endl;
                }
            }
            else
            {
                outFile << line << endl;
            }
        }
        inFile.close();
        outFile.close();
        remove("database.txt");
        (void)rename("temp.txt", "database.txt");
        if (found)
        {
            cout << "User's status changed successfully!!\n";
            Sleep(1000);
            system("CLS");
        }
        else
        {
            cout << "ID not found or status is incorrect.Please Try Again!!\n";
            Sleep(1000);
            system("CLS");
        }
    }
};

class Question
{
    string question;
    string answer;

public:
    Question()
    {
        question = "";
        answer = "";
    }
    void set_question(string q)
    {
        size_t pos;
        while ((pos = q.find("\\n")) != std::string::npos)
        {
            q.replace(pos, 2, "\n");
        }
        question = q;
    }
    void set_answer(string a)
    {
        answer = a;
    }
    bool check(string input)
    {
        if (input == answer)
            return true;
        else
            false;
    }
    void displayQuestion()
    {
        cout << question;
    }
};

class Game
{
protected:
    int id1, score1;
    string category, type;
    Question quiz[30];
    void load_question()
    {
        string path = "Quizs/" + category + "/" + type + "/" + to_string(UtilityFunctions::generateRandom(3)) + ".txt";
        ifstream file(path);
        if (!file.is_open())
        {
            cout << "Can't access quizs\n";
            exit(1);
        }
        string line;
        for (int i = 0; i < 30; i++)
        {
            getline(file, line);
            quiz[i].set_question(line);
            getline(file, line);
            quiz[i].set_answer(line);
        }
        file.close();
    }

public:
    Game(int _id1, string _category, string _type) : id1(_id1), category(_category), type(_type)
    {
        score1 = 0;
        load_question();
    }
    virtual void start_game()
    {
        string ans;
        UtilityFunctions::displayFile("Game/rules1.txt");
        cout << endl;
        system("pause");
        system("CLS");
        bool cont_ = true;
        for (int i = 0; i < 30 && cont_; i++)
        {
            UtilityFunctions::displayFile("Game/top.txt");
            cout << "                                              Question " << (i + 1) << endl;
            UtilityFunctions::displayFile("Game/arrow.txt");
            cout << "\n\n";
            cout << "Current Score: " << score1 << "\n\n\n";
            quiz[i].displayQuestion();
            cout << "Enter your answer: ";
            cin >> ans;
            if (ans == "0")
            {
                char ch;
                cout << "Do you want to quit?(y/n)\n";
                cin >> ch;
                if (ch == 'y' || ch == 'Y')
                {
                    cout << "Quitting game...\n";
                    Sleep(1000);
                    cont_ = false;
                }
                system("CLS");
            }
            if (true == quiz[i].check(ans) && cont_)
            {
                score1++;
                cout << "You'r Correct!!";
                system("COLOR 2f");
            }
            else if (cont_)
            {
                cout << "You'r Wrong!!";
                system("COLOR 4f");
            }
            Sleep(1000);
            system("COLOR 1f");
            system("CLS");
        }
        if (cont_)
        {
            bool top = check_topscore(score1, 0);
            bool personal = check_scores(score1, 0, id1);
            if (top && personal)
            {
                cout << "\nCongrats, you beat the top score in Single Player Mode\n";
            }
            else if (personal)
            {
                cout << "\nCongrats, you beat your high score in Single Player Mode\n";
            }
            else
                cout << "Congrats, you completed the game\n";
        }
    }
    bool check_topscore(int _score, int value)
    {
        ifstream inFile("highscores.txt");
        int score[3];
        bool new_high = false;
        for (int i = 0; i < 3; i++)
        {
            inFile >> score[i];
        }
        inFile.close();
        if (score[value] < _score)
        {
            new_high = true;
            score[value] = _score;
            ofstream outFile("highscores.txt", ios::trunc);
            for (int i = 0; i < 3; i++)
            {
                outFile << score[i] << endl;
            }
            outFile.close();
        }
        return new_high;
    }

    bool check_scores(int _score, int value, int ID, bool won = false, int mode = 0)
    {
        string path = "Profiles/" + to_string(ID) + ".txt";
        ifstream inFile(path);
        int score[5];
        bool new_high = false;
        for (int i = 0; i < 5; i++)
        {
            inFile >> score[i];
        }
        inFile.close();
        if (mode != 0)
        {
            if (won)
                score[3] = score[3] + 1;
            else
                score[4] = score[4] + 1;
        }
        if (score[value] < _score)
        {
            score[value] = _score;
            new_high = true;
        }
        ofstream outFile(path, ios::trunc);
        for (int i = 0; i < 5; i++)
        {
            outFile << score[i] << endl;
        }
        outFile.close();
        return new_high;
    }
};

class GamevsComp : public Game
{
private:
    string comp_turn()
    {
        if (type == "1")
        {
            return to_string(UtilityFunctions::generateRandom(4));
        }
        else if (type == "2")
        {
            return to_string(UtilityFunctions::generateRandom(2));
        }
    }

protected:
    int score2;

public:
    GamevsComp(int _id1, string _category, string _type) : Game(_id1, _category, _type)
    {
        score2 = 0;
    }
    void start_game() override
    {
        string p1, p2;
        UtilityFunctions::displayFile("Game/rules3.txt");
        cout << endl;
        system("pause");
        system("CLS");
        bool cont_ = true;
        for (int i = 0; i < 30 && cont_; i++)
        {
            UtilityFunctions::displayFile("Game/top.txt");
            cout << "                                              Question " << (i + 1) << endl;
            UtilityFunctions::displayFile("Game/arrow.txt");
            cout << "\n\n";
            cout << "Player \t\t\t\t\t Computer " << endl;
            cout << "------ \t\t\t\t\t --------\n";
            cout << "Score : " << score1 << "\t\t\t\t\t"
                 << " Score : " << score2 << "\n\n";
            quiz[i].displayQuestion();
            cout << "Player 1,Enter Your Answer: ";
            cin >> p1;
            if (p1 == "0")
            {
                char ch;
                cout << "Do you want to quit?(y/n)\n";
                cin >> ch;
                if (ch == 'y' || ch == 'Y')
                {
                    cout << "Quitting game...\n";
                    Sleep(1000);
                    cont_ = false;
                }
                system("CLS");
            }
            if (cont_)
            {
                p2 = comp_turn();
                cout << "Computer's Turn : " << p2 << endl;
            }
            if (true == quiz[i].check(p1) && cont_)
            {
                score1++;
                cout << "Player 1 is Correct!!\n";
                system("COLOR 2f");
            }
            else if (cont_)
            {
                score1 = score1 - 1;
                ;
                cout << "Player 1 is wrong!!\n";
                system("COLOR 4f");
            }
            Sleep(1000);
            system("COLOR 1f");
            if (true == quiz[i].check(p2) && cont_)
            {
                score2++;
                cout << "Computer is Correct!!\n";
                system("COLOR 2f");
            }
            else if (cont_)
            {
                score2 = score2 - 1;
                cout << "Computer is wrong!!\n";
                system("COLOR 4f");
            }
            Sleep(2000);
            system("COLOR 1f");
            system("CLS");
        }
        if (cont_)
        {
            bool won = false;
            if (score1 > score2)
                won = true;
            bool top = check_topscore(score1, 2);
            bool personal = check_scores(score1, 2, id1, won, 3);
            if (won && top)
                cout << "You Won!! and have reached a new top score\n";
            else if (won && personal)
                cout << "You Won!! and have reached a new highscore score\n";
            else if (won)
                cout << "You Won!!\n";
            else
                cout << "You lost :(\n";
        }
    }
};

class GamevsPlayer : public GamevsComp
{
private:
    int id2;
    int get_id2()
    {
        int ID;
        string password;
        char choice = 'n';
        do
        {
            bool repeat = false;
            do
            {
                cout << "Player 2, Enter your ID:";
                cin >> ID;
                if (ID <= 0 || ID == id1)
                {
                    cout << "Invalid ID.Please Try again!!\n";
                    repeat = true;
                }
                else
                {
                    cout << "Enter Password:";
                    cin >> password;
                    if (!UtilityFunctions::isValidPassword(password))
                    {
                        cout << "ERROR:Password is invalid.\n";
                        repeat = true;
                    }
                }
            } while (repeat);
            string storedPassword, line;
            int storedId;
            ifstream inFile("database.txt");
            if (!inFile.is_open())
            {
                cout << "ERROR:Can't access database\n";
                exit(-1);
            }
            bool found = false;
            while (getline(inFile, line) && found == false)
            {
                size_t pos = line.find(',');
                if (pos != string::npos)
                {
                    string idStr = line.substr(0, pos);
                    storedId = stoi(idStr);
                    if (ID == storedId)
                    {
                        found = true;
                        if (line.back() != '+')
                        {
                            line = line.substr(pos + 1);
                            pos = line.find(',');
                            if (pos != string::npos)
                            {
                                storedPassword = line.substr(0, pos);

                                if (password == storedPassword)
                                {
                                    cout << "Logged in Successfully\n";
                                    Sleep(1000);
                                    system("CLS");
                                    return ID;
                                }
                                else
                                {
                                    cout << "Incorrect ID or password.Do you want to try again?(y/n)";
                                    cin >> choice;
                                }
                            }
                        }
                        else
                        {
                            cout << "Incorrect ID or password.Do you want to try again?(y/n)";
                            cin >> choice;
                        }
                    }
                }
            }
            cout << "Incorrect ID or password.Do you want to try again?(y/n)";
            cin >> choice;
        } while (choice == 'y' || choice == 'Y');
        return 0;
    }

public:
    GamevsPlayer(int _id1, string _category, string _type) : GamevsComp(_id1, _category, _type)
    {
        id2 = get_id2();
    }
    void start_game() override
    {
        if (id2 != 0)
        {
            string p1, p2;
            UtilityFunctions::displayFile("Game/rules2.txt");
            cout << endl;
            system("pause");
            system("CLS");
            bool cont_1 = true;
            bool cont_2 = true;
            for (int i = 0; i < 30 && cont_1 && cont_2; i++)
            {
                UtilityFunctions::displayFile("Game/top.txt");
                cout << "                                              Question " << (i + 1) << endl;
                UtilityFunctions::displayFile("Game/arrow.txt");
                cout << "\n\n";
                cout << "Player 1 \t\t\t\t\t Player 2" << endl;
                cout << "---------- \t\t\t\t\t ----------\n";
                cout << "Score : " << score1 << "\t\t\t\t\t"
                     << " Score : " << score2 << "\n\n";
                quiz[i].displayQuestion();
                cout << "Player 1,Enter Your Answer: ";
                cin >> p1;
                if (p1 == "0")
                {
                    char ch;
                    cout << "Player 1:Do you want to quit?(y/n)\n";
                    cin >> ch;
                    if (ch == 'y' || ch == 'Y')
                    {
                        cout << "Quitting game...\n";
                        Sleep(1000);
                        cont_1 = false;
                    }
                    system("CLS");
                }
                if (cont_1)
                {
                    cout << "Player 2,Enter Your Answer: ";
                    cin >> p2;
                }
                if (p2 == "0" && cont_1)
                {
                    char ch;
                    cout << "Player 2:Do you want to quit?(y/n)\n";
                    cin >> ch;
                    if (ch == 'y' || ch == 'Y')
                    {
                        cout << "Quitting game...\n";
                        Sleep(1000);
                        cont_2 = false;
                    }
                    system("CLS");
                }
                if (true == quiz[i].check(p1) && cont_1 && cont_2)
                {
                    score1++;
                    cout << "Player 1 is Correct!!\n";
                    system("COLOR 2f");
                }
                else if (cont_1 && cont_2)
                {
                    score1 = score1 - 1;
                    ;
                    cout << "Player 1 is wrong!!\n";
                    system("COLOR 4f");
                }
                Sleep(1000);
                system("COLOR 1f");
                if (true == quiz[i].check(p2) && cont_1 && cont_2)
                {
                    score2++;
                    cout << "Player 2 is Correct!!\n";
                    system("COLOR 2f");
                }
                else if (cont_1 && cont_2)
                {
                    score2 = score2 - 1;
                    cout << "Player 2 is wrong!!\n";
                    system("COLOR 4f");
                }
                Sleep(2000);
                system("COLOR 1f");
                system("CLS");
            }
            bool won_1, won_2;
            if (cont_1 && cont_2)
            {
                if (score1 > score2)
                {
                    won_1 = true;
                    won_2 = false;
                }
                else
                {
                    won_1 = false;
                    won_2 = true;
                }
            }
            else
            {
                won_1 = cont_1;
                won_2 = cont_2;
            }
            if (won_1)
            {
                cout << "Player 1 , You Won!!!\n";
            }
            else if (won_2)
            {
                cout << "Player 2 , You Won!!!\n";
            }
            bool top1 = false, top2 = false;
            if (score1 > score2)
            {
                top1 = check_topscore(score1, 1);
            }
            else
            {
                top2 = check_topscore(score2, 1);
            }
            bool personal1 = check_scores(score1, 1, id1, won_1, 2);
            bool personal2 = check_scores(score2, 1, id2, won_2, 2);
            if (top1 && personal1)
            {
                cout << "Player 1 , you have made a new top score\n";
            }
            else if (personal1)
            {
                cout << "Player 1 , you have made a new personal high score\n";
            }
            if (top2 && personal2)
            {
                cout << "Player 2 , you have made a new top score\n";
            }
            else if (personal2)
            {
                cout << "Player 2 , you have made a new personal high score\n";
            }
        }
        else
        {
            cout << "Can't play game, because player 2 declined\n";
        }
    }
};

int main()
{
    system("COLOR 1f");
    srand(time(nullptr));
    int mode = 0, category = 0, type = 0;
    int id1 = 0;
    bool once = false;
    user_data useless;
    user_data *user_ptr = &useless;
    do
    {
        do
        {
            while (id1 == 0 && _continue)
            {
                int choice;
                system("CLS");
                UtilityFunctions::displayFile("AllMenu/intro.txt");
                cout << "                                 Enter your choice :";
                cin >> choice;
                switch (choice)
                {
                case 1:
                    system("CLS");
                    user_ptr = UtilityFunctions::login();
                    id1 = user_ptr->id;
                    once = true;
                    break;
                case 2:
                    UtilityFunctions::add_user('.');
                    break;
                case 9:
                    system("pause");
                    if (once)
                    {
                        delete user_ptr;
                        user_ptr = NULL;
                    }
                    exit(0);
                default:
                    cout << "Invalid input.Please Try again!\n";
                    Sleep(1000);
                    break;
                }
            }
            if (user_ptr->status == '+')
            {
                Supervisor supvisor(user_ptr);
                supvisor.show();
                id1 = 0;
            }
            else if (user_ptr->status == '*')
            {
                Admin admin(user_ptr);
                admin.show();
                mode = admin.game_mode;
                if (mode != 0)
                {
                    category = admin.category;
                    type = admin.question_type;
                }
                else
                {
                    id1 = 0;
                }
            }
            else if (user_ptr->status == '.')
            {
                Player player(user_ptr);
                player.show();
                mode = player.game_mode;
                if (mode != 0)
                {
                    category = player.category;
                    type = player.question_type;
                }
                else
                {
                    id1 = 0;
                }
            }
        } while (mode == 0 && _continue);
        if (mode == 1)
        {
            Game game(id1, to_string(category), to_string(type));
            game.start_game();
            mode == 0;
        }
        else if (mode == 2)
        {
            GamevsPlayer game(id1, to_string(category), to_string(type));
            game.start_game();
            mode == 0;
        }
        else if (mode == 3)
        {
            GamevsComp game(id1, to_string(category), to_string(type));
            game.start_game();
            mode == 0;
        }
        system("pause");
        system("CLS");
    } while (_continue);
    delete user_ptr;
    system("pause");
    return 0;
}