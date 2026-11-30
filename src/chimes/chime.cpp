#include "chime.hpp"

Chime::Chime(const Mesh& mesh, glm::vec3 top, float wireLength, int wireSegments, float rodLength, float rodRadius, ma_engine& engine)
    : rod(mesh, glm::vec3(0.6f), top, rodLength, rodRadius)
    {
        float segmentLength = wireLength / wireSegments;
        for (int s = 0; s < wireSegments; s++)
        {
            glm::vec3 segmentTop = top - glm::vec3(0, segmentLength * s, 0);
            wires.emplace_back(mesh, glm::vec3(0.0f), segmentTop, segmentLength, 0.02f);
            hangingBody.addPoint(segmentTop);
        }

        glm::vec3 joint = top - glm::vec3(0, wireLength, 0);
        glm::vec3 bottom = joint - glm::vec3(0, rodLength, 0);

        hangingBody.addPoint(joint);
        hangingBody.addPoint(bottom);
        rod.setEnds(joint, bottom);

        for (int i = 0; i < 5; i++)
        {
            ma_sound_init_from_file(&engine, AUDIO_DIR "chime.mp3", MA_SOUND_FLAG_DECODE, NULL, NULL, &sounds[i]);
            ma_sound_set_pitch(&sounds[i], 2.0f / rodLength);
        }
    }

void Chime::hangStep(Wind wind)
{
    hangingBody.step(wind);

    for (size_t i = 0; i < wires.size(); i++)
    {
        wires[i].setEnds(hangingBody.getPosition(i), hangingBody.getPosition(i + 1));
    }

    size_t last = wires.size();
    rod.setEnds(hangingBody.getPosition(last), hangingBody.getPosition(last + 1));
}

void Chime::draw(const glm::mat4& viewProjection) const
{
    for (const Wire& w : wires)
    {
        w.draw(viewProjection);
    }
    rod.draw(viewProjection);
}

void Chime::playSound()
{
    ma_sound_seek_to_pcm_frame(&sounds[soundIndex], 0);
    ma_sound_start(&sounds[soundIndex]);
    soundIndex = (soundIndex + 1) % SOUND_COUNT;
}

void Chime::uninitSound()
{
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        ma_sound_uninit(&sounds[i]);
    }
}

void Chime::push(glm::vec3 offset)
{
    // The last 2 points of the body are the top and bottom of the rod
    size_t last = wires.size();
    hangingBody.movePoint(last, offset);
    hangingBody.movePoint(last + 1, offset);
}