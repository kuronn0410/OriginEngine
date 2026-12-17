#pragma once
#include <chrono>
namespace Origin
{
	class FrameTimer
	{
	public:
		void Start();//計測開始
		void Update();//計測更新
		float GetDeltaTime() const;
		float GetFrameTimeMs() const;
		float GetFrameRate() const;
	private:
		std::chrono::steady_clock::time_point previousTime_{};//前回計測した時刻
		std::chrono::duration<double> deltaTime_{};//前回からの経過時間（秒）

	};
}