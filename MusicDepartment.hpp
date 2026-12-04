#ifndef MUSICDEPARTMENT_HPP
#define MUSICDEPARTMENT_HPP

#include "Department.hpp"

class MusicDepartment : public Department
{
public:
    MusicDepartment();

    std::string getDepartmentType() const override;
};

#endif
