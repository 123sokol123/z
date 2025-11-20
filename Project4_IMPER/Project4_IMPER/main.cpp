// main.cpp
#include <iostream>
#include <string>
#include <chrono>
#include <limits>
#include <bsoncxx/builder/stream/document.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>

int main() {
    mongocxx::instance inst{};
    mongocxx::client client{ mongocxx::uri{"mongodb://localhost:27017"} };
    mongocxx::database db = client["sportmaster_db"];

    while (true) {
        std::cout << "\nSportmaster Mini (pure imperative)\n";
        std::cout << "1. Find product by product_id\n";
        std::cout << "2. Add customer\n";
        std::cout << "3. List all customers\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose option: ";

        int option = 0;
        if (!(std::cin >> option)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (option == 1) {
            std::string pid;
            std::cout << "Enter product_id: ";
            std::getline(std::cin, pid);

            bsoncxx::builder::stream::document filter{};
            filter << "product_id" << pid;
            auto doc_opt = db["products"].find_one(filter.view());
            if (doc_opt) {
                auto d = doc_opt->view();
                std::cout << "product_id: " << std::string(d["product_id"].get_string().value) << "\n";
                std::cout << "name      : " << std::string(d["name"].get_string().value) << "\n";
                std::cout << "size      : " << std::string(d["size"].get_string().value) << "\n";
                std::cout << "price (₽) : " << d["price"].get_int32() << "\n";
                std::cout << "hall      : " << d["hall"].get_int32() << "\n";
                std::cout << "stock     : " << d["stock"].get_int32() << "\n";
            }
            else {
                std::cout << "Product not found.\n";
            }
        }
        else if (option == 2) {
            std::string name, phone, bonus_s;
            int bonus = 0;
            std::cout << "Name: "; std::getline(std::cin, name);
            std::cout << "Phone: "; std::getline(std::cin, phone);
            std::cout << "Bonus points (default 0): "; std::getline(std::cin, bonus_s);
            if (!bonus_s.empty()) bonus = std::stoi(bonus_s);

            bsoncxx::builder::stream::document doc{};
            auto ts = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            doc << "customer_id" << "C" + std::to_string(ts)
                << "name" << name
                << "phone" << phone
                << "bonus_points" << bonus;
            db["customers"].insert_one(doc.view());
            std::cout << "Customer added.\n";
        }
        else if (option == 3) {
            auto cursor = db["customers"].find({});
            for (auto&& d : cursor) {
                std::cout << "customer_id: " << std::string(d["customer_id"].get_string().value) << "\n";
                std::cout << "name      : " << std::string(d["name"].get_string().value) << "\n";
                std::cout << "phone     : " << std::string(d["phone"].get_string().value) << "\n";
                std::cout << "bonus_pts : " << d["bonus_points"].get_int32() << "\n";
                std::cout << "----------------------\n";
            }
        }
        else if (option == 4) {
            break;
        }
        else {
            std::cout << "Unknown option. Try again.\n";
        }
    }

    return 0;
}
