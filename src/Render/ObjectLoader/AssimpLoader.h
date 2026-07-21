#pragma once
#include <string>

class Model;

// Assimp ile model yukler (FBX, DAE, GLTF gibi OBJ disi formatlar).
// Sahne agacindaki dugum donusumlerini vertexlere baker (FBX olcek/eksen sorunu),
// malzeme renklerini ve hem harici hem gomulu dokulari Model'a aktarir.
// Basarisizsa nullptr doner.
Model* LoadModelWithAssimp(const std::string& path);
