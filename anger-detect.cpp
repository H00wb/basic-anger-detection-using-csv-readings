#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

struct Sample {
	double electroDermalActivity;
};

std::vector<Sample> readEDA(const std::string& file)
{
	std::ifstream f{ file };
	std::vector<Sample> data;
	std::string line;

	while (std::getline(f, line)) {
		std::stringstream ss(line);
		std::string token;
		std::vector<std::string> tokens;

		while (std::getline(ss,token,','))
			tokens.push_back(token);

		if (tokens.size() < 7)
			continue;
		
		std::string type = tokens[3];

		if (type == "EA")
		{
			double electroDermalActivity = std::stod(tokens[6]);
			data.push_back({ electroDermalActivity});
		}
	}
	return data;
}

double computeSlope(const std::vector<Sample>& w) {
	return w.back().electroDermalActivity - w.front().electroDermalActivity;
}

double computeMean(const std::vector<Sample>& w) {
	double sum = 0;
	for (auto& s : w)
		sum += s.electroDermalActivity;

	return sum / w.size();
}

bool detectAnger(double slope, double mean)
{
	return (slope > 0.002 && mean > 0.03);
}

enum State {CALM,RISING,ANGER};

State update(State s, bool trigger)
{
	switch (s) {
	case CALM:
		return trigger ? RISING : CALM;
	case RISING:
		return trigger ? ANGER : CALM;
	case ANGER:
		return trigger ? ANGER : CALM;
	}

	return CALM;
}





int main()
{
	auto file = readEDA("EDAReadings.csv");
	double slope = computeSlope(file);
	double mean = computeMean(file);

	State currentState = CALM;

	currentState = update(currentState, detectAnger(slope, mean));

	if (currentState == ANGER)
	{
		std::cout << "Alarm! This person is ANGRY";
		// also should trigger some functions to relax honestly.
	} else if (currentState == RISING)
	{
		std::cout << "Tension is rising for this person ";
	}
	else {
		std::cout << "He's calm";
	}

}

