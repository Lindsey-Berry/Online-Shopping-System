#ifndef BOOKDEPARTMENT_HPP
#define BOOKDEPARTMENT_HPP

#include "Department.hpp"

class BookDepartment : public Department
{
public:
    BookDepartment();

    std::string getDepartmentType() const override;
};

#endif
