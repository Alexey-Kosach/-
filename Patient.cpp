#include "Patient.h"

int Patient::nextId = 1;

Patient::Patient() : id(nextId++), name("") {}

Patient::Patient(const std::string &name, const Ward &ward, const std::string &doctorName, const int id)
    : id(id > 0 ? id : nextId++), name(name), ward(ward), doctorName(doctorName) 
{
    if (this->id >= nextId) nextId = this->id + 1;
}

int Patient::getId() const noexcept { return id; }
const std::string &Patient::getName() const noexcept { return name; }
const Ward &Patient::getWard() const noexcept { return ward; }
const std::string &Patient::getDoctorName() const noexcept { return doctorName; }
const std::vector<std::string> &Patient::getDiagnoses() const noexcept { return diagnoses; }

void Patient::addDiagnosis(const std::string &diagnosis) { diagnoses.push_back(diagnosis); }

bool Patient::hasDiagnosis(const std::string &diagnosis) const noexcept
{
    for (const std::string &d : diagnoses)
        if (d == diagnosis) return true;
    return false;
}

std::string Patient::getInfo() const
{
    return "ID: " + std::to_string(id) + "\n   ФИО: " + name + 
           "\n   Палата: " + ward.getNumber() + 
           "\n   Лечащий врач: " + doctorName;
}
