#pragma once
#include <vector>
#include <miniaudio.h>
#include "engine/mesh.hpp"
#include "wire.hpp"
#include "rod.hpp"
#include "physics/hangingBody.hpp"
#include "physics/hangable.hpp"

constexpr int SOUND_COUNT = 5;

// Chime object that contains hanging physics with wire segments and the rod at the end
class Chime : public Hangable
{
public:
    Chime(const Mesh& mesh, glm::vec3 top, float wireLength, int wireSegments, float rodLength, float rodRadius, ma_engine& engine);

    void hangStep(Wind wind) override;
    void draw(const glm::mat4& viewProjection) const;
    void playSound();
    void uninitSound();
    Rod& getRod() { return rod; }
    void push(glm::vec3 offset);


private:
    std::vector<Wire> wires;
    Rod rod;
    HangingBody hangingBody;
    ma_sound sounds[SOUND_COUNT];
    int soundIndex = 0;
};