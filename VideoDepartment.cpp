#include "VideoDepartment.hpp"

VideoDepartment::VideoDepartment() : Department("Video", 4)
{

}

std::string VideoDepartment::getDepartmentType() const
{
	return "Video Department";
}