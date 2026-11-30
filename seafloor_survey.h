/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;
  void reset(int robotCount);
  // bool hasDebris() const; // EXAMPLE

private:
  std::vector<std::vector<int>> debrisLocations;
  int countDebris(int robot, int firstSegment, int lastSegment) const;
  // int discoveriesRecorded = 0; // EXAMPLE
};
