#ifndef SOFTBODY_H
#define SOFTBODY_H

#include <glm/glm.hpp>

#include <vector>

#include "softBodyNode.h"

struct softBody
{
	std::vector<softBodyNode> pNodes;
	std::vector<float> restLengths;
};

#endif // !SOFTBODY_H
