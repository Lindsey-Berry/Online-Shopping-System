#ifndef VIDEODEPARTMENT_HPP
#define VIDEODEPARTMENT_HPP

#include "Department.hpp"

class VideoDepartment : public Department
{
public:
    VideoDepartment();

    std::string getDepartmentType() const override;
};

#endif
