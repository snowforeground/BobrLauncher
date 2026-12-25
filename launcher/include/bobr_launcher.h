#ifndef BOBR_LAUNCHER_H
#define BOBR_LAUNCHER_H

class bobr_launcher {
public:
  bobr_launcher();

  ~bobr_launcher();

private:
  /**
   * @brief Checking launcher updates
   */
  void check_updates();

  /**
   * @brief Fetch minecraft versions
   */
  void get_mc_versions();
};

#endif
