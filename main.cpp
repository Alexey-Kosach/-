#include <iostream>
#include <vector>
#include <variant> 
#include "Hospital.h"
#include "MedicalWorker.h"
#include "Patient.h"

int main() {
    system("chcp 65001 > nul");

    Hospital hospital;
  

    MedicalWorker derivedWorker("Алексеев А.А.", Specialization("Терапевт"), "Врач", 1000);
    Patient derivedPatient("Сидоров С.С.", Ward("999"), "Неизвестный врач", 1001);

    // Коллекция объектов разных типов
    std::vector<std::variant<MedicalWorker, Patient>> baseCollection;
    baseCollection.push_back(derivedWorker);
    baseCollection.push_back(derivedPatient);

    std::cout << "\n=== Коллекция разнородных объектов ===" << std::endl;
    for (const auto& item : baseCollection)
    {
        // std::visit вызывает getInfo() у того типа, который лежит внутри
        std::visit([](const auto& obj) {
            std::cout << obj.getInfo() << "\n" << std::endl;
        }, item);
    }

    return 0;
}
