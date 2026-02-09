#pragma once
#include <chrono>
#include <unordered_map>



using HighResClock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<HighResClock>;
using Duration = std::chrono::duration<double>;

class Clock
{
public:
	Clock();
	~Clock() = default;

	void tick();

	void pause();
	void resume();
	void toggle_pause();
	bool isPaused() const;

	double getFps() const;
	double getDeltaTime() const;
	double getElapsedTime() const;

	double getTimeScale() const;
	void setTimeScale(float timeScale);

	void reset();

	void setFpsUpdateInterval(float interval);

private:

	TimePoint m_current_time;
	TimePoint m_last_time;
	TimePoint m_start_time;

	float m_delta_time;
	float m_raw_delta_time;
	double m_total_time;
	float m_time_scale;

	unsigned int m_frame_count;
	float m_fps_update_interval;
	float m_fps_accumulator;
	float m_fps;

	double m_fixed_timestep;
	double m_fixed_time_accumulator; // i will do it later

	bool m_is_paused;
	bool m_use_fixed_timestep;
};


class Profiler {
public:
	Profiler() = default;
	~Profiler() = default;

	void begin(const std::string& label);
	void end(const std::string& label);

	double getDuration(const std::string& label);

private:
	std::unordered_map<std::string, TimePoint> m_begin_time_point;
	std::unordered_map<std::string, TimePoint> m_end_time_point;
};