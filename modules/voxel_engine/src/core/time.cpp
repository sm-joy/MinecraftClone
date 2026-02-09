#include "Time.hpp"

Clock::Clock() :
	m_start_time(HighResClock::now()),
	m_delta_time(0.0f),
	m_raw_delta_time(0.0f),
	m_total_time(0.0f),
	m_time_scale(1.0f),
	m_is_paused(false),
	m_frame_count(0),
	m_fps_update_interval(1.0f),
	m_fps_accumulator(0.0f),
	m_fps(0.0f),
	m_use_fixed_timestep(false),
	m_fixed_timestep(1.0f / 60.0f),
	m_fixed_time_accumulator(0.0f)
{
	m_current_time = m_start_time;
	m_last_time = m_start_time;
}


void Clock::tick()
{
	if (m_is_paused)
	{
		m_delta_time = 0.0f;
		m_raw_delta_time = 0.0f;
		return;
	}

	m_last_time = m_current_time;
	m_current_time = HighResClock::now();

	Duration dt = m_current_time - m_last_time;
	m_raw_delta_time = dt.count();
	m_delta_time = m_raw_delta_time * m_time_scale;
	m_total_time += m_delta_time;

	m_frame_count++;
	m_fps_accumulator += m_delta_time;
	if (m_fps_accumulator >= m_fps_update_interval)
	{
		m_fps = static_cast<float>(m_frame_count) / m_fps_accumulator;
		m_fps_accumulator = 0.0f;
		m_frame_count = 0;
	}
}

void Clock::pause() { m_is_paused = true; }
void Clock::resume() { m_is_paused = false; }
void Clock::toggle_pause() { m_is_paused = !m_is_paused; }
bool Clock::isPaused() const { return m_is_paused; }

double Clock::getFps() const { return m_fps; }
double Clock::getDeltaTime() const { return m_delta_time; }
double Clock::getElapsedTime() const { return m_total_time; };

double  Clock::getTimeScale() const { return m_time_scale; }
void Clock::setTimeScale(float timeScale) { m_time_scale = (timeScale > 0.0f) ? timeScale : 0.0f; }

void Clock::reset()
{
	m_start_time = HighResClock::now();
	m_current_time = m_start_time;
	m_last_time = m_start_time;
	m_delta_time = 0.0f;
	m_total_time = 0.0f;
	m_frame_count = 0;
	m_fps_accumulator = 0.0f;
	m_fps = 0.0f;
	m_fixed_time_accumulator = 0.0f;
}

void Clock::setFpsUpdateInterval(float interval) { m_fps_update_interval = (interval > 0.0f) ? interval : 1.0f; }


void Profiler::begin(const std::string& label) {
	m_begin_time_point.insert_or_assign(label, HighResClock::now());
}

void Profiler::end(const std::string& label) {
	m_end_time_point.insert_or_assign(label, HighResClock::now());
}

double Profiler::getDuration(const std::string& label) {
	std::unordered_map<std::string, TimePoint>::iterator it = m_begin_time_point.find(label);
	if (it == m_begin_time_point.end()) {
		return 0.0f;
	}
	TimePoint& begin_time_point = it->second;

	it = m_end_time_point.find(label);
	if (it == m_end_time_point.end()) {
		return 0.0f;
	}

	TimePoint& end_time_point = it->second;

	return Duration(end_time_point - begin_time_point).count();
}
