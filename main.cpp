#include <iostream>
#include <string>
#include <iomanip>

constexpr bool DEBUG = true; // Ramy
const int MAX_STUDENTS = 40;
const double MAX_FINAL = 50.0;
const double MAX_COURSEWORK = 20.0;
const double MAX_MIDTERM = 30.0;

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
        if (midterm_grade > MAX_MIDTERM || midterm_grade < 0)
        {
            cout << "midterm grade is invalid range is 0 to 30\n";
            return false;
        }
        if (coursework_grade > MAX_COURSEWORK || coursework_grade < 0)
        {
            cout << "coursework grade is invalid range is 0 to 20\n";
            return false;
        }
        if (finalexam_grade > MAX_FINAL || finalexam_grade < 0)
        {
            cout << "final exam grade is invalid range is 0 to 50\n";
            return false;
        }
        return true;
    }

    // returns -1 on fail
    double class_avr(void)
    {
        if (count == 0)
        {
            return -1.0;
        }
        double avr = 0;
        for (int i = 0; i < count; i++)
        {
            avr += total_grades_by_index(i);
        }
        avr = avr / count;
        return avr;
    }

    string get_letter_grade(double total)
    {
        if (total >= 90.0)
            return "A";
        else if (total >= 85.0)
            return "B+";
        else if (total >= 80.0)
            return "B";
        else if (total >= 75.0)
            return "C+";
        else if (total >= 70.0)
            return "C";
        else if (total >= 60.0)
            return "D";
        else
            return "F";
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
            cout << "id: " << ids[i]
                 << " name: " << names[i]
                 << " midterm: " << grades_midterm[i]
                 << " coursework: " << grades_coursework[i]
                 << " final: " << grades_final[i]
                 << " total: " << total_grades_by_index(i) << endl;
        }
        cout << "---------------------------------------------\n";
    }
    void display_top3() {}
    void display_above_avg() {}
    void display_student_report(int id)
    {
        int index = find_index_by_id(id);
        if (index == -1)
        {
            cout << "smt is wrong how did u even get here\n";
            cout << "this shouldn't be possible\n";
        }
        double total = total_grades_by_index(index);
        double mid_prc = (grades_midterm[index] / MAX_MIDTERM) * 100;
        double cw_prc = (grades_coursework[index] / MAX_COURSEWORK) * 100;
        double final_prc = (grades_final[index] / MAX_FINAL) * 100;
        string Status = (total >= 60.00) ? "PASSED" : "FAILED";

        // string cmp = (total > class_avg)   ? "(Above Average)"
        //              : (total < class_avg) ? "(Below Average)"
        //                                    : "(At Average)";

        // total width 46
        cout
            << "+--------------------------------------------+\n";

        cout << "| " << left << setw(43) << "STUDENT REPORT CARD" << "|\n";
        cout << "| " << left << setw(43) << "ECE151 - Intro to Programming" << "|\n";

        cout << "+--------------------------------------------+\n";

        cout << "| Student Name : " << left << setw(28) << names[index] << "|\n";
        cout << "| Student ID   : " << left << setw(28) << ids[index] << "|\n";

        cout << "+--------------------------------------------+\n";

        cout << fixed << setprecision(2);
        cout << "| " << left << setw(15) << "Component"
             << "| " << right << setw(7) << "Score" << " "
             << "| " << right << setw(5) << "Max" << " "
             << "| " << right << setw(7) << "Percent" << " |\n";

        cout << "| " << left << setw(15) << "Midterm"
             << "| " << right << setw(7) << grades_midterm[index] << " "
             << "| " << right << setw(5) << MAX_MIDTERM << " "
             << "| " << right << setw(6) << mid_prc << "% |\n";

        cout << "| " << left << setw(15) << "Coursework"
             << "| " << right << setw(7) << grades_coursework[index] << " "
             << "| " << right << setw(5) << MAX_COURSEWORK << " "
             << "| " << right << setw(6) << cw_prc << "% |\n";

        cout << "| " << left << setw(15) << "Final Exam"
             << "| " << right << setw(7) << grades_final[index] << " "
             << "| " << right << setw(5) << MAX_FINAL << " "
             << "| " << right << setw(6) << final_prc << "% |\n";

        cout << "+--------------------------------------------+\n";

        cout << "| Total score : " << left << setw(29) << total << "|\n";
        cout << "| Class Average : " << left << setw(27) << class_avr() << "|\n";
        cout << "| Letter Grade : " << left << setw(28) << get_letter_grade(total) << "|\n";
        cout << "| Status : " << left << setw(34) << Status << "|\n";

        cout << "+--------------------------------------------+\n";
    }
};

int main(void)
{
    Database db;

    if (DEBUG)
    {
        db.student_add(261000946, "Ramy Abdallah", 25, 19, 45);     // 89.0 (B+)
        db.student_add(261000947, "Mohand Ehab", 28, 18, 47);       // 93.0 (A)
        db.student_add(261000948, "Tamim Ahmed", 24, 17, 41);       // 82.0 (B)
        db.student_add(261000949, "Marwan Elmetwaly", 22, 16, 38);  // 76.0 (C+)
        db.student_add(261000950, "Nadia Mansour", 20, 15, 36);     // 71.0 (C)
        db.student_add(261000951, "Tarek Soliman", 18, 14, 30);     // 62.0 (D)
        db.student_add(261000952, "Salma Farouk", 15, 12, 20);      // 47.0 (F)
        db.student_add(261000953, "Hossam El-Din", 27, 19, 44);     // 90.0 (A)
        db.student_add(261000954, "Mona Ibrahim", 21, 16, 39);      // 76.0 (C+)
        db.student_add(261000955, "Karim Abdelrahman", 12, 10, 18); // 40.0 (F)
    }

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
            int id = 0;
            bool first_try = true;
            do
            {
                if (!first_try)
                {
                    cout << "id doesn't exsits pls try again\n";
                }
                first_try = false;

                cout << "Enter ID for report card: ";
                cin >> id;
            } while (db.find_index_by_id(id) == -1);
            db.display_student_report(id);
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
