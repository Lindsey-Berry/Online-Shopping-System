#include "DepartmentFactory.hpp"
#include "BookDepartment.hpp"
#include "MusicDepartment.hpp"
#include "SoftwareDepartment.hpp"
#include "VideoDepartment.hpp"

std::unique_ptr<Department> BookFactory::createDepartment()
{
    return std::make_unique<BookDepartment>();
}

std::unique_ptr<Department> MusicFactory::createDepartment()
{
    return std::make_unique<MusicDepartment>();
}

std::unique_ptr<Department> SoftwareFactory::createDepartment()
{
    return std::make_unique<SoftwareDepartment>();
}

std::unique_ptr<Department> VideoFactory::createDepartment()
{
    return std::make_unique<VideoDepartment>();
}