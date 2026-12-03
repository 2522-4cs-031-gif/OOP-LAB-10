#include <iostream>
#include <string>
using namespace std;

class Item {
private:
    string name;
    double price;
    int qty;

public:
    Item() : name(""), price(0), qty(0) {}
    Item(const string& n, double p, int q) : name(n), price(p), qty(q) {}

    double subtotal() const { return price * qty; }
    int getQty() const { return qty; }
    void addQty(int extra) { qty += extra; }

    bool operator==(const Item& other) const { return name == other.name; }

    friend ostream& operator<<(ostream& out, const Item& item) {
        out << item.name << " x" << item.qty << " = Rs. " << item.subtotal();
        return out;
    }
};

class Catalog {
private:
    static const int SIZE = 4;
    string names[SIZE] = { "Milk", "Bread", "Eggs", "Rice" };
    double prices[SIZE] = { 220, 150, 30, 320 };

public:
    bool isValid(int number) const { return number >= 1 && number <= SIZE; }

    Item makeItem(int number, int qty) const {
        return Item(names[number - 1], prices[number - 1], qty);
    }

    const string* getNames() const { return names; }
    int size() const { return SIZE; }
};

class Bill {
private:
    static const int MAX = 20;
    Item items[MAX];
    int count;

public:
    Bill() : count(0) {}

    Bill& operator+=(const Item& item) {
        int i = 0;
        while (i < count && !(items[i] == item)) {
            i++;
        }
        if (i < count) {
            items[i].addQty(item.getQty());
        } else if (count < MAX) {
            items[count] = item;
            count++;
        }
        return *this;
    }

    double total() const {
        double sum = 0;
        for (int i = 0; i < count; i++) {
            sum += items[i].subtotal();
        }
        return sum;
    }

    const Item* getItems() const { return items; }
    int size() const { return count; }
};

class BillView {
public:
    template <typename T>
    void showList(const string& heading, const T list[], int n) {
        cout << heading << endl;
        for (int i = 0; i < n; i++) {
            cout << i + 1 << ". " << list[i] << endl;
        }
    }

    int askProduct() {
        int number = 0;
        cout << "Product number (0 = finish): ";
        cin >> number;
        return number;
    }

    int askQty() {
        int qty = 0;
        cout << "Quantity: ";
        cin >> qty;
        return qty;
    }

    void showTotal(double total) {
        cout << "TOTAL: Rs. " << total << endl;
    }

    void showMessage(const string& message) {
        cout << message << endl;
    }
};

class BillController {
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;

public:
    BillController(Catalog& c, Bill& b, BillView& v) : catalog(c), bill(b), view(v) {}

    void run() {
        view.showList("Products:", catalog.getNames(), catalog.size());

        int number = view.askProduct();
        while (number != 0) {
            if (!catalog.isValid(number)) {
                view.showMessage("No such product");
            } else {
                int qty = view.askQty();
                if (qty <= 0) {
                    view.showMessage("Invalid quantity");
                } else {
                    bill += catalog.makeItem(number, qty);
                }
            }
            number = view.askProduct();
        }

        view.showList("Your bill:", bill.getItems(), bill.size());
        view.showTotal(bill.total());
    }
};

int main() {
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}