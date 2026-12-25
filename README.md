Работу выполнил Помаскин Макар Андреевич, группа 5381.

Сборка через Makefile: make

Сборка без Makefile: g++ -std=c++17 -ILogger -ILevels -ISave -IField -IGame -IGame/Movement -IGame/Spawner -IRobot -IRobot/Abilities -IStatuses -IVisualization main.cpp Logger/log.cpp Logger/logger.cpp Levels/fixed_levels.cpp Levels/infinite_levels.cpp Levels/random_levels.cpp Save/save_manager.cpp Field/cell.cpp Field/field.cpp Field/point.cpp Game/actions.cpp Game/difficulty.cpp Game/game_state.cpp Game/game.cpp Game/input.cpp Game/menu.cpp Game/Movement/movement.cpp Game/Spawner/spawner.cpp Robot/robot.cpp Robot/Abilities/base_ability.cpp Robot/Abilities/distance_attack.cpp Robot/Abilities/heal_myself.cpp Robot/Abilities/region_attack.cpp Robot/Abilities/teleportation.cpp Statuses/burn.cpp Statuses/reboot.cpp Statuses/shield.cpp Statuses/slowdown.cpp Statuses/status.cpp Visualization/custom_view.cpp Visualization/default_view.cpp Visualization/renderer.cpp -o main.exe

Запуск: ./main.exe
