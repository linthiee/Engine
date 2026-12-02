#pragma once
#include "Export.h"
#include "Frame.h"
#include "Timer.h"
#include <vector>
#include <Vector2.h>

class BASEGAME_API Animation
{
public:
	Animation();
	~Animation();

	void Update(Timer& timer);

	void AddFrame(Vector2(frames),
		Vector2(frameSize),
		float textureWidth, float textureHeigth,
		float durationInSecs);

	void AddFrames(Vector2(frames),
		Vector2(frameSize),
		float textureWidth, float textureHeigth,
		float durationInSecs,
		int frameCount);

	int CurrentFrame();

	std::vector<Frame>& GetFrames();

	bool HasFrameChanged();

private:

	int _previousFrame;
	int _currentFrame;

	float _currentTime;
	float _length;

	std::vector<Frame> _frames;
};