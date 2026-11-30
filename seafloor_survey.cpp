/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
void SeafloorSurvey::recordDebris(Location location)
{
  debrisLocations[location.robot].push_back(location.segment);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  const int robotCount = debrisLocations.size();

  if (robotCount == 0)
  {
    return 0;
  }

  const int firstSegment = location.segment - SIGNAL_RANGE;
  const int lastSegment = location.segment + SIGNAL_RANGE;

  int signal = countDebris(
      location.robot, firstSegment, lastSegment);

  if (robotCount > 1)
  {
    const int left = (location.robot + robotCount - 1) % robotCount;
    signal += countDebris(left, firstSegment, lastSegment);
  }

  if (robotCount > 2)
  {
    const int right = (location.robot + 1) % robotCount;
    signal += countDebris(right, firstSegment, lastSegment);
  }

  return signal;
}

void SeafloorSurvey::reset(int robotCount)
{
  debrisLocations.clear();
  debrisLocations.resize(robotCount);
}

int SeafloorSurvey::countDebris(
    int robot, int firstSegment, int lastSegment) const
{
  const std::vector<int> &segments = debrisLocations[robot];
  int count = 0;

  for (int segment : segments)
  {
    if (segment >= firstSegment && segment <= lastSegment)
    {
      ++count;
    }
  }

  return count;
}

/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/