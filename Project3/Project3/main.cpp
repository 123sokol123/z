// main.cpp
#include <iostream>
#include <string>
#include <chrono>
#include <limits>

#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/json.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>

using namespace std;

static mongocxx::instance g_instance{};
static mongocxx::client g_client{ mongocxx::uri{"mongodb://localhost:27017"} };
static mongocxx::database g_db = g_client["sportmaster_db"];

static void print_separator() { cout << "----------------------------------------" << endl; }

// ---------------------------
// Поиск товара по product_id
// ---------------------------
void find_product_by_id(const string& id) {
    try {
        auto coll = g_db["products"];
        bsoncxx::builder::stream::document filter{};
        filter << "product_id" << id;
        auto maybe_doc = coll.find_one(filter.view());
        if (!maybe_doc) {
            cout << "Product with id '" << id << "' not found." << endl;
            return;
        }
        auto doc = maybe_doc->view();
        cout << "Product found:" << endl;
        cout << "  product_id: " << std::string(doc["product_id"].get_string().value) << endl;
        cout << "  name      : " << std::string(doc["name"].get_string().value) << endl;
        cout << "  size      : " << std::string(doc["size"].get_string().value) << endl;
        cout << "  price (₽) : " << doc["price"].get_int32() << endl;
        cout << "  hall      : " << doc["hall"].get_int32() << endl;
        cout << "  stock     : " << doc["stock"].get_int32() << endl;
    }
    catch (const std::exception& e) {
        cout << "Error in find_product_by_id: " << e.what() << endl;
    }
}

// ---------------------------
// Добавление покупателя
// ---------------------------
void add_customer(const string& name, const string& phone, int bonus_points) {
    if (name.empty() || phone.empty()) { cout << "Name and phone must not be empty." << endl; return; }
    try {
        auto coll = g_db["customers"];
        bsoncxx::builder::stream::document doc{};
        auto ts = chrono::duration_cast<chrono::seconds>(
            chrono::system_clock::now().time_since_epoch()
        ).count();
        string cid = "C" + std::to_string(ts);
        doc << "customer_id" << cid
            << "name" << name
            << "phone" << phone
            << "bonus_points" << bonus_points;
        coll.insert_one(doc.view());
        cout << "Customer added with id: " << cid << endl;
    }
    catch (const std::exception& e) {
        cout << "Error in add_customer: " << e.what() << endl;
    }
}

// ---------------------------
// Вывод всех покупателей
// ---------------------------
void list_all_customers() {
    try {
        auto coll = g_db["customers"];
        auto cursor = coll.find({});
        cout << "Customers in DB:" << endl;
        int count = 0;
        for (auto&& doc : cursor) {
            cout << "  customer_id: " << std::string(doc["customer_id"].get_string().value) << endl;
            cout << "    name      : " << std::string(doc["name"].get_string().value) << endl;
            cout << "    phone     : " << std::string(doc["phone"].get_string().value) << endl;
            cout << "    bonus_pts : " << doc["bonus_points"].get_int32() << endl;
            print_separator();
            ++count;
        }
        if (count == 0) cout << "  (no customers)" << endl;
    }
    catch (const std::exception& e) {
        cout << "Error in list_all_customers: " << e.what() << endl;
    }
}

// ---------------------------
// Меню
// ---------------------------
void print_menu() {
    cout << endl;
    cout << "Sportmaster Mini (console) - menu" << endl;
    cout << "1. Find product by product_id" << endl;
    cout << "2. Add customer" << endl;
    cout << "3. List all customers" << endl;
    cout << "4. Exit" << endl;
    cout << "Choose option: ";
}

// ---------------------------
// main
// ---------------------------
int main() {
    cout << "Sportmaster console app. Connecting to MongoDB..." << endl;
    try {
        auto admin_db = g_client["admin"];
        bsoncxx::builder::stream::document ping{};
        ping << "ping" << 1;
        admin_db.run_command(ping.view());
        cout << "Connected to MongoDB at mongodb://localhost:27017" << endl;
    }
    catch (const std::exception& e) {
        cout << "Warning: cannot ping MongoDB: " << e.what() << endl;
    }

    while (true) {
        print_menu();
        int option = 0;
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Try again." << endl;
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (option == 1) {
            cout << "Enter product_id: ";
            string pid; std::getline(cin, pid);
            if (!pid.empty()) find_product_by_id(pid);
            else cout << "product_id cannot be empty." << endl;
        }
        else if (option == 2) {
            cout << "Add customer" << endl;
            cout << "  Name: "; string name; std::getline(cin, name);
            cout << "  Phone: "; string phone; std::getline(cin, phone);
            cout << "  Bonus points (integer, default 0): "; string bonus_s; std::getline(cin, bonus_s);
            int bonus = 0; try { if (!bonus_s.empty()) bonus = std::stoi(bonus_s); }
            catch (...) { bonus = 0; }
            add_customer(name, phone, bonus);
        }
        else if (option == 3) {
            list_all_customers();
        }
        else if (option == 4) {
            cout << "Exit." << endl;
            break;
        }
        else {
            cout << "Unknown option. Try again." << endl;
        }
    }
    return 0;
}
