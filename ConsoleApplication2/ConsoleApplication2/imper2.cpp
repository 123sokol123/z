#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <bsoncxx/json.hpp>
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <locale>

int asd12()
{
    // Устанавливаем русскую локаль для корректного вывода
    std::setlocale(LC_ALL, "Russian");

    // Инициализация MongoDB C++ драйвера
    mongocxx::instance instance{};
    mongocxx::client client{ mongocxx::uri{"mongodb://localhost:27017"} };

    // Подключение к базе данных и коллекции
    auto collection = client["students_db"]["students_en"];

    // ===== Условие 1 =====
    // Вывести средний балл студентов, имя которых начинается на букву 'A'
    std::cout << "===== Студенты, имя которых начинается на букву 'A' =====\n\n";

    // Извлекаем все документы из коллекции
    auto cursor = collection.find({});

    // Перебираем документы (каждый студент — отдельный документ)
    for (auto&& doc : cursor)
    {
        try
        {
            // Извлекаем поля из документа
            std::string surname(doc["surname"].get_string().value);
            std::string name(doc["name"].get_string().value);
            std::string patronymic(doc["patronymic"].get_string().value);
            int age = doc["age"].get_int32().value;

            // Извлекаем массив оценок
            std::vector<double> grades;
            for (auto&& g : doc["grades"].get_array().value)
            {
                // Оценки могут храниться как int32 или double — обрабатываем оба случая
                if (g.type() == bsoncxx::type::k_int32)
                    grades.push_back(g.get_int32().value);
                else if (g.type() == bsoncxx::type::k_double)
                    grades.push_back(g.get_double().value);
            }

            // Проверяем, что оценки есть
            if (!grades.empty())
            {
                // Считаем средний балл
                double avg_grade = std::accumulate(grades.begin(), grades.end(), 0.0) / grades.size();

                // --- Условие 1: имя начинается на 'A' ---
                if (!name.empty() && (name[0] == 'A' || name[0] == 'a'))
                {
                    // Вывод информации о студенте
                    std::cout << "ФИО: " << surname << " " << name << " " << patronymic << std::endl;
                    std::cout << "Возраст: " << age << std::endl;
                    std::cout << "Средний балл: " << avg_grade << std::endl;
                    std::cout << "------------------------" << std::endl;
                }
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Ошибка при чтении документа: " << e.what() << std::endl;
        }
    }

    // ===== Условие 2 =====
    // Вывести максимальный балл студентов младше 19 лет и со средним баллом < 3.5
    std::cout << "\n===== Студенты младше 19 лет и со средним баллом < 3.5 =====\n\n";

    // Повторно получаем курсор, так как find() нельзя использовать повторно
    cursor = collection.find({});

    // Повторно перебираем документы
    for (auto&& doc : cursor)
    {
        try
        {
            // Извлекаем поля из документа
            std::string surname(doc["surname"].get_string().value);
            std::string name(doc["name"].get_string().value);
            std::string patronymic(doc["patronymic"].get_string().value);
            int age = doc["age"].get_int32().value;

            // Извлекаем массив оценок
            std::vector<double> grades;
            for (auto&& g : doc["grades"].get_array().value)
            {
                if (g.type() == bsoncxx::type::k_int32)
                    grades.push_back(g.get_int32().value);
                else if (g.type() == bsoncxx::type::k_double)
                    grades.push_back(g.get_double().value);
            }

            // Проверяем, что оценки есть
            if (!grades.empty())
            {
                // Считаем средний и максимальный балл
                double avg_grade = std::accumulate(grades.begin(), grades.end(), 0.0) / grades.size();
                double max_grade = *std::max_element(grades.begin(), grades.end());

                // --- Условие 2: возраст < 19 и средний балл < 3.5 ---
                if (age < 19 && avg_grade < 3.5)
                {
                    std::cout << "ФИО: " << surname << " " << name << " " << patronymic << std::endl;
                    std::cout << "Возраст: " << age << std::endl;
                    std::cout << "Средний балл: " << avg_grade << std::endl;
                    std::cout << "Максимальный балл: " << max_grade << std::endl;
                    std::cout << "------------------------" << std::endl;
                }
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Ошибка при чтении документа: " << e.what() << std::endl;
        }
    }

    return 0;
}
