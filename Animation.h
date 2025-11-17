#ifndef ANIMATION_H
#define ANIMATION_H

#include "raylib.h"
#include <string>
#include <vector>

struct Frame {
    Rectangle sourceRect;
    float duration;
};

class Animation {
private:
    std::vector<Frame> frames;
    int currentFrame;
    float frameTimer;
    bool looping;
    bool finished;

public:
    Animation();
    void AddFrame(const Rectangle& rect, float duration);
    void Update(float deltaTime);
    void Reset();
    void SetLooping(bool loop) { looping = loop; }

    Rectangle GetCurrentFrame() const;
    bool IsFinished() const { return finished; }
    int GetFrameCount() const { return frames.size(); }
};

#endif
