/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"
#include <vector>
#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership)
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
}

SearchResult Search::findShipwreck()
{
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
  const std::vector<Location> &abysses = mothership.getAbysses();
  const int robotCount = mothership.getRobotCount();
  std::vector<int> lastSegments(robotCount, TETHER_LENGTH);
  for (const Location &abyss : abysses)
  {
    lastSegments[abyss.robot] =
        std::min(lastSegments[abyss.robot], abyss.segment - 1);
  }
  seafloorSurvey.reset(robotCount);

  bool keepSearching = true;

  while (keepSearching){
    keepSearching = false;

    for (int robot = 0; robot < mothership.getRobotCount(); ++robot)
    {
      int lastSegment = lastSegments[robot];

      if (mothership.getRobotPosition(robot) >= lastSegment)
      {
        continue;
      }

      keepSearching = true;
      mothership.switchToRobot(robot);
      const int position = mothership.getRobotPosition(robot);
      const int signal = seafloorSurvey.getSignalStrength({robot, position});
      const int extraDistance = std::min(signal, 10) * SIGNAL_RANGE;
      int searchDistance = 2 * SIGNAL_RANGE + extraDistance;

      lastSegment = std::min(lastSegment, position + searchDistance);
      
      while (mothership.getRobotPosition(robot) < lastSegment)
      {
        const int safeDistance = lastSegment - mothership.getRobotPosition(robot);
        DriveResult result = mothership.driveActiveRobot(
            std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));

        if (result.reason == DriveStopReason::ShipwreckFound)
        {
          return SearchResult{true, Location{robot, mothership.getRobotPosition(robot)}};
        }

        if (result.reason == DriveStopReason::DebrisFound)
        {
          seafloorSurvey.recordDebris({robot, mothership.getRobotPosition(robot)});
        }
      }
    }
  }
  return SearchResult{false, Location{}};
}
