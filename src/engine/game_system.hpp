#pragma once
#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "ecm.hpp"

class Scene;//forward definition

class GameSystem{
public:
    static void start(unsigned int width, unsigned int height, 
                      const std::string& name, const float& time_step);
    static void clean();
    static void reset();
    static void set_active_scene(const std::shared_ptr<Scene>& act_sc);
    static std::shared_ptr<Scene> &get_active_scene(){return _active_scene;}

    static void set_video_mode(unsigned int width, unsigned int height, bool fullscreen);
    static void toggle_fullscreen();
    static void cycle_resolution();
    static bool is_fullscreen();
    static sf::Vector2u get_resolution();

private:
    static void _init();
    static void _update(const float &dt);
    static void _render();
    static void _apply_view(unsigned int win_w, unsigned int win_h);
    static std::shared_ptr<Scene> _active_scene;
    static sf::RenderWindow *_window;
    static std::string _title;
    static unsigned int _logical_width;
    static unsigned int _logical_height;
    static unsigned int _window_width;
    static unsigned int _window_height;
    static bool _fullscreen;
    static int _res_index;
};

class Scene {
public:
  Scene() = default;

  virtual ~Scene() = default;
  virtual void update(const float &dt);
  virtual void render();
  virtual void load() = 0;
  virtual void unload();
  std::vector<std::shared_ptr<Entity>> &get_entities(){return _entities.list;}

protected:
  EntityManager _entities;
};