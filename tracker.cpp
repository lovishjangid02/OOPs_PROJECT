#include <iostream>
#include <fstream>
#include <string>
#include <limits>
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
            throw "Batch is full!";

        if (f <= 0)
            throw "Invalid Fee!";

        s[count] = Student(id, n, f);
        count++;
        Student::totalStudents++;

        ofstream file("admissions.txt", ios::app);

file << "========== ADMISSION DETAILS ==========\n";

file << "Student ID   : " << id << endl;
file << "Student Name : " << n << endl;
file << "Batch Name   : " << name << endl;
file << "Total Fee    : " << f << endl;
file << "Paid Fee     : 0" << endl;
file << "Pending Fee  : " << f << endl;

file << "========================================\n\n";

file.close();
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

        if (amount <= 0)
            throw "Invalid Payment!";

        if (amount > s[pos].pendingFee())
            throw "Amount is greater than pending fee!";

        s[pos].paid += amount;

        ofstream file("admissions.txt", ios::app);
        file << "========== PAYMENT DETAILS ==========\n";
        file << "Student ID   : " << id << endl;
        file << "Amount Paid  : " << amount << endl;
        file << "========================================\n\n";
        file.close();

        cout << "\nFee Paid Successfully!\n";
    }

    void display()
    {
        float totalPaid = 0, totalPending = 0;

        cout << "\nBatch Name: " << name;
        cout << "\nCapacity: " << capacity;
        cout << "\nTotal Students: " << count;

        for (int i = 0; i < count; i++)
        {
            cout << "\n\nStudent ID: " << s[i].id;
            cout << "\nStudent Name: " << s[i].name;
            cout << "\nTotal Fee: " << s[i].fee;
            cout << "\nPaid Fee: " << s[i].paid;
            cout << "\nPending Fee: " << s[i].pendingFee();

            totalPaid += s[i].paid;
            totalPending += s[i].pendingFee();
        }

        cout << "\n\nTotal Fee Collected: " << totalPaid;
        cout << "\nTotal Pending Fee: " << totalPending << endl;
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
            throw "Maximum Batch Limit Reached!";

        if (c <= 0 || c > 50)
            throw "Invalid Batch Capacity!";

        b[batchCount] = Batch(n, c);
        batchCount++;

        cout << "\nBatch Created Successfully!\n";
    }

    void enrollStudent(int batchNo, string id, string n, float fee)
    {
        if (batchNo < 1 || batchNo > batchCount)
            throw "Invalid Batch Number!";

        for (int i = 0; i < batchCount; i++)
        {
            if (b[i].searchStudent(id) != -1)
                throw "Student ID Already Exists!";
        }

        b[batchNo - 1].addStudent(id, n, fee);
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
            cout << "\n====== BATCH REPORT ======\n";
            b[i].display();
        }
    }
};


int main()
{
    Institute obj;
    int choice;

    do
    {
        cout << "\n\n===== COACHING INSTITUTE TRACKER =====\n";
        cout << "1. Create Batch\n";
        cout << "2. Add Student\n";
        cout << "3. Pay Fee\n";
        cout << "4. Display Batch Report\n";
        cout << "5. Total Enrolments\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid Input!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try
        {
            if (choice == 1)
            {
                string name;
                int capacity;

                cout << "Enter Batch Name: ";
                getline(cin, name);

                cout << "Enter Batch Capacity: ";
                cin >> capacity;

                obj.createBatch(name, capacity);
            }

            else if (choice == 2)
            {
                int batchNo;
                string id, name;
                float fee;

                cout << "Enter Batch Number: ";
                cin >> batchNo;

                cout << "Enter Student ID: ";
                cin >> id;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter Student Name: ";
                getline(cin, name);

                cout << "Enter Total Fee: ";
                cin >> fee;

                obj.enrollStudent(batchNo, id, name, fee);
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
            {
                obj.showReport();
            }

            else if (choice == 5)
            {
                cout << "\nTotal Students Enrolled: "
                     << Student::totalStudents << endl;
            }

            else if (choice == 6)
            {
                cout << "\nThank You!\n";
            }

            else
            {
                cout << "\nInvalid Choice!\n";
            }
        }

        catch (const char* msg)
        {
            cout << "\nError: " << msg << endl;
        }

    } while (choice != 6);

    return 0;
}