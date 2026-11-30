#include <iostream>
#include <vector>
#include <functional>
#include "Hospital.h"
#include "Person.h"
#include "MedicalWorker.h"
#include "Patient.h"
#include "Ward.h"
#include "Specialization.h"
#include "Observation.h"

int main() {
    system("chcp 65001 > nul");

    Hospital hospital;
  
    
    // 1. Создаем объекты ТОЛЬКО наследников
    MedicalWorker derivedWorker("Алексеев Алексей Алексеевич", Specialization("Терапевт"), "Врач", 1000);
    Patient derivedPatient("Базовый пациент", Ward("999"), "Неизвестный врач", 1001);

    // 2. Коллекция базового типа (храним ссылки на Person)
    std::vector<std::reference_wrapper<const Person>> baseCollection;
    
    // 3. Заполняем её наследниками
    baseCollection.push_back(std::cref(derivedWorker));
    baseCollection.push_back(std::cref(derivedPatient));

    // 4. Итерируем как коллекцию базового класса
    std::cout << "\n=== Коллекция базового типа ===" << std::endl;
    for (const Person &item : baseCollection)
        std::cout << item.getInfo() << "\n" << std::endl;

    return 0;
}
