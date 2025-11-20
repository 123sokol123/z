#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <bsoncxx/json.hpp>
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <locale>

int asd1()
{
    std::setlocale(LC_ALL, "Russian");

    mongocxx::instance instance{};
    mongocxx::client client{ mongocxx::uri{"mongodb://localhost:27017"} };

    auto collection = client["students_db"]["students_en"];
    auto cursor = collection.find({});

    for (auto&& doc : cursor)
    {
        try
        {
            std::string surname(doc["surname"].get_string().value);
            std::string name(doc["name"].get_string().value);
            std::string patronymic(doc["patronymic"].get_string().value);
            int age = doc["age"].get_int32().value;

            std::vector<int> grades;
            for (auto&& g : doc["grades"].get_array().value)
                grades.push_back(g.get_int32().value);

            // фильтр: только студенты младше 19
            if (age < 19 && !grades.empty())
            {
                int max_grade = *std::max_element(grades.begin(), grades.end());
                double avg_grade = static_cast<double>(std::accumulate(grades.begin(), grades.end(), 0)) / grades.size();

                std::cout << "Full name: " << surname << " " << name << " " << patronymic << std::endl;
                std::cout << "Age: " << age << std::endl;
                std::cout << "Average grade: " << avg_grade << std::endl;
                std::cout << "Maximum grade: " << max_grade << std::endl;
                std::cout << "------------------------" << std::endl;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error reading document: " << e.what() << std::endl;
        }
    }

    return 0;
}
