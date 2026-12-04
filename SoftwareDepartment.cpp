#include "SoftwareDepartment.hpp"

SoftwareDepartment::SoftwareDepartment() : Department("Software", 3)
{

}

std::string SoftwareDepartment::getDepartmentType() const
{
	return "Software Department";
}