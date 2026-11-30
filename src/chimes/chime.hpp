#pragma once
#include <vector>
#include "engine/mesh.hpp"
#include "wire.hpp"
#include "rod.hpp"
#include "physics/hangingBody.hpp"
#include "physics/hangable.hpp"

class Chime : public Hangable
{
public:
    Chime(const Mesh& mesh, glm::vec3 top, float wireLength, int wireSegments, float rodLength, float rodRadius);

    void hangStep(Wind wind) override;
    void draw(const glm::mat4& viewProjection) const;

    Rod& getRod() { return rod; }
    void push(glm::vec3 offset);


private:
    std::vector<Wire> wires;
    Rod rod;
    HangingBody hangingBody;
};