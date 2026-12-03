#include <iostream>
#include <string>
using namespace std;

class Gradebook {
private:
    static const int MAX = 10;
    string course;
    string names[MAX];
    int marks[MAX];
    int count;

public:
    Gradebook(const string& courseName) : course(courseName), count(0) {}

    bool addStudent(const string& name, int mark) {
        if (count >= MAX || mark < 0 || mark > 100) {
            return false;
        }
        names[count] = name;
        marks[count] = mark;
        count++;
        return true;
    }

    string getCourse() const { return course; }
    int getCount() const { return count; }
    string getName(int i) const { return names[i]; }
    int getMarks(int i) const { return marks[i]; }

    double average() const {
        if (count == 0) {
            return 0;
        }
        int total = 0;
        for (int i = 0; i < count; i++) {
            total += marks[i];
        }
        return static_cast<double>(total) / count;
    }

    int topIndex() const {
        if (count == 0) {
            return -1;
        }
        int top = 0;
        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) {
                top = i;
            }
        }
        return top;
    }
};

class ReportView {
public:
    virtual void showReport(const Gradebook& book) = 0;
    virtual ~ReportView() {}
};

class TableView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse() << " (table) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : " << book.getMarks(i) << endl;
        }
    }
};

class ChartView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse() << " (chart, * = 10 marks) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : "
                 << string(book.getMarks(i) / 10, '*') << endl;
        }
    }
};

class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse() << " (summary) ---" << endl;
        cout << "Students: " << book.getCount() << endl;
        cout << "Average : " << book.average() << endl;
        int top = book.topIndex();
        if (top != -1) {
            cout << "Top : " << book.getName(top) << endl;
        }
    }
};

class GradeView : public ReportView {
private:
    char letterGrade(int mark) const {
        if (mark >= 80) return 'A';
        if (mark >= 65) return 'B';
        if (mark >= 50) return 'C';
        return 'F';
    }

public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse() << " (grades) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : " << letterGrade(book.getMarks(i)) << endl;
        }
    }
};

class ReportController {
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& m) : model(m), view(nullptr) {}

    void setView(ReportView* v) { view = v; }

    void show() {
        if (view == nullptr) {
            cout << "No view selected" << endl;
            return;
        }
        view->showReport(model);
    }
};

int main() {
    Gradebook book("OOP");
    book.addStudent("Ali", 78);
    book.addStudent("Sara", 91);
    book.addStudent("Omar", 55);
    book.addStudent("Hina", 66);

    ReportController controller(book);
    controller.show();

    TableView table;
    ChartView chart;
    SummaryView summary;
    ReportView* views[3] = { &table, &chart, &summary };

    for (int i = 0; i < 3; i++) {
        controller.setView(views[i]);
        controller.show();
    }

    GradeView grades;
    controller.setView(&grades);
    controller.show();

    return 0;
}