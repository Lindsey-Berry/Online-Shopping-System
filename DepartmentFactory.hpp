#ifndef DEPARTMENTFACTORY_HPP
#define DEPARTMENTFACTORY_HPP

#include <memory>
#include "Department.hpp"

class DepartmentFactory
{
public:
    virtual ~DepartmentFactory() = default;

    virtual std::unique_ptr<Department> createDepartment() = 0;
};

class BookFactory : public DepartmentFactory
{
public:
    std::unique_ptr<Department> createDepartment() override;
};

class MusicFactory : public DepartmentFactory
{
public:
    std::unique_ptr<Department> createDepartment() override;
};

class SoftwareFactory : public DepartmentFactory
{
public:
    std::unique_ptr<Department> createDepartment() override;
};

class VideoFactory : public DepartmentFactory
{
public:
    std::unique_ptr<Department> createDepartment() override;
};

#endif
