#include <iostream>
#include <string>
using namespace std;

//Model
class Task {
private:
    string title;
    bool done;

public:
    Task() : title(""), done(false) {}
    Task(const string& taskTitle) : title(taskTitle), done(false) {}

    void markDone() {
        done = true;
    }

    string getTitle() const {
        return title;
    }

    bool isDone() const {
        return done;
    }
};

// Model
class TodoList {
private:
    Task tasks[10];
    int count;

public:
    TodoList() : count(0) {}

    bool add(const string& title) {
        if (count >= 10) {
            return false;
        }
        tasks[count] = Task(title);
        count++;
        return true;
    }

    bool markDone(int number) {
        if (number < 1 || number > count) {
            return false;
        }
        tasks[number - 1].markDone();
        return true;
    }

    int getCount() const {
        return count;
    }

    int countDone() const {
        int doneCount = 0;
        for (int i = 0; i < count; i++) {
            if (tasks[i].isDone()) {
                doneCount++;
            }
        }
        return doneCount;
    }

    const Task& getTask(int i) const {
        return tasks[i];
    }
};

// View:
class TodoView {
public:
    int showMenu() const {
        int choice;
        cout << "1.Add 2.Done 3.Show 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    string askTitle() const {
        string title;
        cout << "Task title: ";
        getline(cin >> ws, title);
        return title;
    }

    int askNumber() const {
        int number;
        cout << "Task number: ";
        cin >> number;
        return number;
    }

    void showTasks(const TodoList& list) const {
        int total = list.getCount();
        for (int i = 0; i < total; i++) {
            const Task& t = list.getTask(i);
            cout << (i + 1) << ". [" << (t.isDone() ? "x" : " ") << "] " << t.getTitle() << endl;
        }
        cout << "Done: " << list.countDone() << "/" << total << endl;
    }

    void showMessage(const string& message) const {
        cout << message << endl;
    }
};

// Controller
class TodoController {
private:
    TodoList& model;
    TodoView& view;

public:
    TodoController(TodoList& listModel, TodoView& listView)
        : model(listModel), view(listView) {}

    void run() {
        int choice;
        while ((choice = view.showMenu()) != 0) {
            switch (choice) {
                case 1: {
                    string title = view.askTitle();
                    if (model.add(title)) {
                        view.showMessage("Task added");
                    } else {
                        view.showMessage("Todo list is full");
                    }
                    break;
                }
                case 2: {
                    int number = view.askNumber();
                    if (model.markDone(number)) {
                        view.showMessage("Task marked as done");
                    } else {
                        view.showMessage("Invalid task number");
                    }
                    break;
                }
                case 3:
                    view.showTasks(model);
                    break;
                default:
                    view.showMessage("Invalid choice");
                    break;
            }
        }
        view.showMessage("Goodbye");
    }
};

int main() {
    TodoList list;
    TodoView view;
    TodoController controller(list, view);
    controller.run();
    return 0;
}