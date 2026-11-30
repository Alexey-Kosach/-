#include <iostream>
#include <vector>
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
    
    hospital.addWard(Ward("101"));
    hospital.addWard(Ward("102"));
    hospital.addSpecialization(Specialization("Терапевт"));

    MedicalWorker w1("Иванов Иван Иванович", Specialization("Терапевт"), "Врач-терапевт");
    hospital.addWorker(w1);
    
    Patient p1("Петров Пётр Петрович", Ward("101"), "Иванов Иван Иванович");
    hospital.addPatient(p1);

  
    
    // 1. Создаем обычную коллекцию базового типа
    std::vector<Person> baseCollection;

    // 2. Создаем наследников (можно взять уже созданных w1 и p1)
    baseCollection.push_back(w1);
    baseCollection.push_back(p1);

    // 3. Итерируем как коллекцию базового класса
    std::cout << "\n=== Коллекция базового типа ===" << std::endl;
    for (const Person &item : baseCollection)
    {
        std::cout << item.getInfo() << "\n" << std::endl;
    }

    return 0;
}
