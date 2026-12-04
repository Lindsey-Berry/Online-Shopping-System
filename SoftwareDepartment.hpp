#ifndef SOFTWAREDEPARTMENT_HPP
#define SOFTWAREDEPARTMENT_HPP

#include "Department.hpp"

class SoftwareDepartment : public Department
{
public:
    SoftwareDepartment();

    std::string getDepartmentType() const override;
};

#endif
