#ifndef MC_INSTANCER_MANAGER_H
#define MC_INSTANCER_MANAGER_H

#include <filesystem>
#include <string>
#include <vector>

typedef struct instance {
  std::filesystem::path _path;
  std::string name, version, type;
} INSTANCE;

class mc_instancer_manager {
public:
  mc_instancer_manager();

  ~mc_instancer_manager();

  void scan();

  void call(std::string name);

private:
  // Instance object

  std::vector<instance> instances{};
};

#endif
