#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student
{
public:
    string id, name;
    float fee, paid;

    static int totalStudents;

    Student()
    {
        id = "";
        name = "";
        fee = 0;
        paid = 0;
    }

    Student(string i, string n, float f)
    {
        id = i;
        name = n;
        fee = f;
        paid = 0;
    }

    float pendingFee()
    {
        return fee - paid;
    }
};

int Student::totalStudents = 0;



class Batch
{
public:
    string name;
    int capacity, count;
    Student s[50];

    Batch()
    {
        name = "";
        capacity = 0;
        count = 0;
    }

    Batch(string n, int c)
    {
        name = n;
        capacity = c;
        count = 0;
    }

    void addStudent(string id, string n, float f)
    {
        if (count >= capacity)
            throw "Batch is Full!";

        if (f <= 0)
            throw "Invalid Fee!";

        ofstream file("admissions.txt", ios::app);

        if (!file)
            throw "File could not be opened!";

        s[count] = Student(id, n, f);
        count++;
        Student::totalStudents++;

        file << "\n========== ADMISSION ==========\n";
        file << "Student ID   : " << id << endl;
        file << "Student Name : " << n << endl;
        file << "Batch Name   : " << name << endl;
        file << "Total Fee    : " << f << endl;
        file << "Paid Fee     : 0" << endl;
        file << "Pending Fee  : " << f << endl;
        file << "===============================\n";

        file.close();

        cout << "\nStudent Added Successfully!\n";
    }

    
    int searchStudent(string id)
    {
        for (int i = 0; i < count; i++)
        {
            if (s[i].id == id)
                return i;
        }

        return -1;
    }


    void payFee(string id, float amount)
    {
        int pos = searchStudent(id);

        if (pos == -1)
            throw "Student Not Found!";

        if (amount <= 0 || amount > s[pos].pendingFee())
            throw "Invalid Payment Amount!";

        ofstream file("admissions.txt", ios::app);

        if (!file)
            throw "File could not be opened!";

        s[pos].paid += amount;

        file << "\n========== FEE PAYMENT ==========\n";
        file << "Student ID     : " << id << endl;
        file << "Payment Amount : " << amount << endl;
        file << "Total Paid     : " << s[pos].paid << endl;
        file << "Pending Fee    : " << s[pos].pendingFee() << endl;
        file << "=================================\n";

        file.close();

        cout << "\nFee Paid Successfully!\n";
    }

    void display()
    {
        float collected = 0, pending = 0;

        cout << "\nBatch Name: " << name;
        cout << "\nCapacity: " << capacity;
        cout << "\nTotal Students: " << count;

        for (int i = 0; i < count; i++)
        {
            cout << "\n\nStudent ID: " << s[i].id;
            cout << "\nName: " << s[i].name;
            cout << "\nTotal Fee: " << s[i].fee;
            cout << "\nPaid Fee: " << s[i].paid;
            cout << "\nPending Fee: " << s[i].pendingFee();

            collected += s[i].paid;
            pending += s[i].pendingFee();
        }

        cout << "\n\nTotal Fee Collected: " << collected;
        cout << "\nTotal Pending Fee: " << pending << endl;
    }

    void pendingReport()
    {
        int found = 0;

        cout << "\nBatch Name: " << name;
        cout << "\nPending Fee Students:\n";

        for (int i = 0; i < count; i++)
        {
            if (s[i].pendingFee() > 0)
            {
                cout << "\nStudent ID: " << s[i].id;
                cout << "\nStudent Name: " << s[i].name;
                cout << "\nPending Fee: " << s[i].pendingFee() << endl;

                found++;
            }
        }

        if (found == 0)
            cout << "No Pending Fees!\n";
    }
};


class Institute
{
public:
    Batch b[10];
    int batchCount;

    Institute()
    {
        batchCount = 0;
    }

    void createBatch(string n, int c)
    {
        if (batchCount >= 10)
            throw "Batch Limit Reached!";

        if (c <= 0 || c > 50)
            throw "Invalid Capacity!";

        b[batchCount] = Batch(n, c);
        batchCount++;

        cout << "\nBatch Created Successfully!\n";
    }

   
    void enrollStudent(int no, string id, string n, float fee)
    {
        if (no < 1 || no > batchCount)
            throw "Invalid Batch Number!";

        for (int i = 0; i < batchCount; i++)
        {
            if (b[i].searchStudent(id) != -1)
                throw "Duplicate Student ID!";
        }

        b[no - 1].addStudent(id, n, fee);
    }

    void payment(string id, float amount)
    {
        for (int i = 0; i < batchCount; i++)
        {
            if (b[i].searchStudent(id) != -1)
            {
                b[i].payFee(id, amount);
                return;
            }
        }

        throw "Student Not Found!";
    }

    
    void showReport()
    {
        if (batchCount == 0)
        {
            cout << "\nNo Batch Available!\n";
            return;
        }

        for (int i = 0; i < batchCount; i++)
        {
            cout << "\n========== BATCH REPORT ==========\n";
            b[i].display();
        }
    }

    void showPendingReport()
    {
        if (batchCount == 0)
        {
            cout << "\nNo Batch Available!\n";
            return;
        }

        cout << "\n========== PENDING FEE REPORT ==========\n";

        for (int i = 0; i < batchCount; i++)
        {
            b[i].pendingReport();
        }
    }
};



int main()
{
    Institute obj;
    int choice;

    do
    {
        cout << "\n===== COACHING INSTITUTE TRACKER =====\n";
        cout << "1. Create Batch\n";
        cout << "2. Add Student\n";
        cout << "3. Pay Fee\n";
        cout << "4. Display Batch Report\n";
        cout << "5. Total Enrolments\n";
        cout << "6. Exit\n";
        cout << "7. Pending Fee Report\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        try
        {
            if (choice == 1)
            {
                string name;
                int capacity;

                cout << "Enter Batch Name: ";
                getline(cin >> ws, name);

                cout << "Enter Capacity: ";
                cin >> capacity;

                obj.createBatch(name, capacity);
            }

            else if (choice == 2)
            {
                int no;
                string id, name;
                float fee;

                cout << "Enter Batch Number: ";
                cin >> no;

                cout << "Enter Student ID: ";
                cin >> id;

                cout << "Enter Student Name: ";
                getline(cin >> ws, name);

                cout << "Enter Total Fee: ";
                cin >> fee;

                obj.enrollStudent(no, id, name, fee);
            }

            else if (choice == 3)
            {
                string id;
                float amount;

                cout << "Enter Student ID: ";
                cin >> id;

                cout << "Enter Payment Amount: ";
                cin >> amount;

                obj.payment(id, amount);
            }

            else if (choice == 4)
                obj.showReport();

            else if (choice == 5)
                cout << "\nTotal Students: "
                     << Student::totalStudents << endl;

            else if (choice == 6)
                cout << "\nThank You!\n";

            else if (choice == 7)
                obj.showPendingReport();

            else
                cout << "\nInvalid Choice!\n";
        }

        catch (const char* msg)
        {
            cout << "\nError: " << msg << endl;
        }

    } while (choice != 6);

    return 0;
}