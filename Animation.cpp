#include "Animation.h"

Animation::Animation() {
    currentFrame = 0;
    frameTimer = 0;
    looping = true;
    finished = false;
}

void Animation::AddFrame(const Rectangle& rect, float duration) {
    Frame frame;
    frame.sourceRect = rect;
    frame.duration = duration;
    frames.push_back(frame);
}

void Animation::Update(float deltaTime) {
    if (frames.empty() || finished) return;

    frameTimer += deltaTime;

    if (frameTimer >= frames[currentFrame].duration) {
        frameTimer = 0;
        currentFrame++;

        if (currentFrame >= frames.size()) {
            if (looping) {
                currentFrame = 0;
            }
            else {
                currentFrame = frames.size() - 1;
                finished = true;
            }
        }
    }
}

void Animation::Reset() {
    currentFrame = 0;
    frameTimer = 0;
    finished = false;
}

Rectangle Animation::GetCurrentFrame() const {
    if (frames.empty()) return { 0, 0, 0, 0 };
    return frames[currentFrame].sourceRect;
}