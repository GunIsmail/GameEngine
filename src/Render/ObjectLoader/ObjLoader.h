// ObjLoader.h
#pragma once
#include <string>
#include <vector>

bool LoadObj(const std::string& path,
             std::vector<float>& outVertices,
             std::vector<unsigned int>& outIndices);
