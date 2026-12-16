#include <iostream>
#include <string>

constexpr bool DEBUG = true; // Ramy
const int MAX_STUDENTS = 40;

using namespace std;

class Database
{

private:
    // data stored in parallel arrays
    // id name midterm_grade coursework_grade grades_finalexam
    int ids[MAX_STUDENTS];
    string names[MAX_STUDENTS];
    double grades_midterm[MAX_STUDENTS];
    double grades_coursework[MAX_STUDENTS];
    double grades_final[MAX_STUDENTS];
    int count = 0; // number of students in the database

public:
    // return -1 if not found
    int find_index_by_id(int id) const
    {

        for (int i = 0; i < count; i++)
        {
            if (ids[i] == id)
            {
                return i;
            }
        }
        return -1;
    }
    // WARNING assumes database is correct and id exists pls check before using fails silantly or returns garbage best used with find_index_by_id(int id)
    double total_grades_by_index(int index) const
    {
        return grades_coursework[index] + grades_midterm[index] + grades_final[index];
    }

    // return true if grades are in range
    bool check_grades(double midterm_grade = 0,
                      double coursework_grade = 0,
                      double finalexam_grade = 0) const
    {
        if (midterm_grade > 30 || midterm_grade < 0)
        {
            cout << "midterm grade is invalid range is 0 to 30\n";
            return false;
        }
        if (coursework_grade > 20 || coursework_grade < 0)
        {
            cout << "coursework grade is invalid range is 0 to 20\n";
            return false;
        }
        if (finalexam_grade > 50 || finalexam_grade < 0)
        {
            cout << "final exam grade is invalid range is 0 to 50\n";
            return false;
        }
        return true;
    }

    void student_add(int id,
                     string name,
                     double midterm_grade = 0,
                     double coursework_grade = 0,
                     double finalexam_grade = 0)
    {
        if (count >= MAX_STUDENTS)
        {
            cout << "database is full\n";
            return;
        }
        if (find_index_by_id(id) != -1)
        {
            cout << "id already exists\n";
            return;
        }
        if (name.empty())
        {
            cout << "name cannot be empty\n";
            return;
        }
        if (!check_grades(midterm_grade, coursework_grade, finalexam_grade))
        {
            return;
        }

        ids[count] = id;
        names[count] = name;
        grades_midterm[count] = midterm_grade;
        grades_coursework[count] = coursework_grade;
        grades_final[count] = finalexam_grade;
        count++;
    }
    void student_remove(int id)
    {
        int index = find_index_by_id(id);
        if (index == -1)
        {
            cout << "id doesn't exist\n";
            return;
        }
        for (int i = index; i < count - 1; i++)
        {
            ids[i] = ids[i + 1];
            names[i] = names[i + 1];
            grades_midterm[i] = grades_midterm[i + 1];
            grades_final[i] = grades_final[i + 1];
            grades_coursework[i] = grades_coursework[i + 1];
        }
        count--;
    }
    void student_edit_id(int id, int new_id)
    {
        int index = find_index_by_id(id);
        int new_id_index = find_index_by_id(new_id);

        if (index != -1)
        {
            if (new_id_index == -1)
            {
                ids[index] = new_id;
            }
            else
            {
                cout << "id already exists\n";
            }
        }
        else
        {
            cout << "id doesn't exist\n";
        }
    }
    // WARNING doesn't check the input data pls check before using
    void student_edit_name(int id, string new_name)
    {
        if (new_name.empty())
        {
            cout << "name cannot be empty\n";
            return;
        }
        int index = find_index_by_id(id);
        if (index != -1)
        {
            names[index] = new_name;
        }
        else
        {
            cout << "id doesn't exist\n";
        }
    }
    void student_edit_grade_midterm(int id, double new_grade)
    {
        int index = find_index_by_id(id);
        if (index != -1)
        {
            if (check_grades(new_grade, 0, 0))
            {
                grades_midterm[index] = new_grade;
            }
        }
        else
        {
            cout << "id doesn't exist\n";
        }
    }
    void student_edit_grade_final(int id, double new_grade)
    {
        int index = find_index_by_id(id);
        if (index != -1)
        {
            if (check_grades(0, 0, new_grade))
            {
                grades_final[index] = new_grade;
            }
        }
        else
        {
            cout << "id doesn't exist\n";
        }
    }
    void student_edit_grade_coursework(int id, double new_grade)
    {
        int index = find_index_by_id(id);
        if (index != -1)
        {
            if (check_grades(0, new_grade, 0))
            {
                grades_coursework[index] = new_grade;
            }
        }
        else
        {
            cout << "id doesn't exist\n";
        }
    }

    void print_histogram() {}
    void display_stats() {}
    void display_all() // mohand
    {
        for (int i = 0; i < count; i++)
        {
            cout << "---------------------------------------------\n";
            cout << "id: " << ids[i] << " name: " << names[i] << " midterm: " << grades_midterm[i] << " coursework: " << grades_coursework[i] << " final: " << grades_final[i] << " total: " << total_grades_by_index(i) << endl;
        }
        cout << "---------------------------------------------\n";
    }
    void display_top3() {}
    void display_above_avg() {}
    void display_student_report()
    {
    }
};

int main(void)
{
    Database db;
    int choice = 0;
    do
    {
        cout << "\n--- Student Records Manager ---\n";
        cout << "1. Add student\n";
        cout << "2. Display all students\n";
        cout << "3. Search by ID\n";
        cout << "4. Edit student marks\n";
        cout << "5. Delete student\n";
        cout << "6. Class statistics\n";
        cout << "7. Top 3 students\n";
        cout << "8. Above-average students (Bonus)\n";
        cout << "9. Student report card (Bonus)\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number.\n";
            choice = -1; // keep loop running
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            int id;
            string name;
            double mid, cw, fin;

            cout << "Enter ID: ";
            cin >> id;
            cin.ignore(10000, '\n'); // clear newline before getline

            cout << "Enter name: ";
            getline(cin, name);

            cout << "Enter midterm (/30), coursework (/20), final (/50): ";
            cin >> mid >> cw >> fin;

            db.student_add(id, name, mid, cw, fin);
            break;
        }
        case 2:
            db.display_all();
            break;
        case 3:
        {
            int id;
            cout << "Enter ID to search: ";
            cin >> id;
            int idx = db.find_index_by_id(id);
            if (idx == -1)
            {
                cout << "Student not found.\n";
            }
            else
            {
                cout << "Found at index " << idx << " | Total: "
                     << db.total_grades_by_index(idx) << "/100\n";
            }
            break;
        }
        case 4:
        {
            int id;
            double mid, cw, fin;
            cout << "Enter ID to edit: ";
            cin >> id;
            if (db.find_index_by_id(id) == -1)
            {
                cout << "id doesn't exist\n";
                break;
            }
            cout << "Enter new midterm (/30), coursework (/20), final (/50): ";
            cin >> mid >> cw >> fin;
            db.student_edit_grade_midterm(id, mid);
            db.student_edit_grade_coursework(id, cw);
            db.student_edit_grade_final(id, fin);
            break;
        }
        case 5:
        {
            int id;
            cout << "Enter ID to delete: ";
            cin >> id;
            db.student_remove(id);
            break;
        }
        case 6:
            // db.print_statistics();
            break;
        case 7:
            // db.print_top_three();
            break;
        case 8:
            // db.print_above_average();
            break;
        case 9:
        {
            int id;
            cout << "Enter ID for report card: ";
            cin >> id;
            // db.print_report_card(id);
            break;
        }
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
