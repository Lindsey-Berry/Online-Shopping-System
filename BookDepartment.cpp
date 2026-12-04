#include "BookDepartment.hpp"

BookDepartment::BookDepartment() : Department("Books", 1)
{

}

std::string BookDepartment::getDepartmentType() const
{
	return "Book Department";
}