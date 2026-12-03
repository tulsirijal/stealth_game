#include <algorithm>
#include "game_system.hpp"
#include "renderer.hpp"

std::shared_ptr<Scene> GameSystem::_active_scene;
sf::RenderWindow *GameSystem::_window = nullptr;
std::string GameSystem::_title;
unsigned int GameSystem::_logical_width = 800;
unsigned int GameSystem::_logical_height = 650;
unsigned int GameSystem::_window_width = 800;
unsigned int GameSystem::_window_height = 650;
bool GameSystem::_fullscreen = false;
int GameSystem::_res_index = 0;

static const sf::Vector2u kResolutions[] = {
    {800, 650},
    {1280, 720},
    {1920, 1080}
};

void GameSystem::_apply_view(unsigned int win_w, unsigned int win_h) {
    if (!_window || win_w == 0 || win_h == 0) return;

    sf::View view(sf::FloatRect(0.f, 0.f,
                                static_cast<float>(_logical_width),
                                static_cast<float>(_logical_height)));

    float window_ratio = static_cast<float>(win_w) / static_cast<float>(win_h);
    float view_ratio = static_cast<float>(_logical_width) / static_cast<float>(_logical_height);
    float size_x = 1.f;
    float size_y = 1.f;
    float pos_x = 0.f;
    float pos_y = 0.f;

    if (window_ratio > view_ratio) {
        size_x = view_ratio / window_ratio;
        pos_x = (1.f - size_x) * 0.5f;
    } else {
        size_y = window_ratio / view_ratio;
        pos_y = (1.f - size_y) * 0.5f;
    }

    view.setViewport(sf::FloatRect(pos_x, pos_y, size_x, size_y));
    _window->setView(view);
}

void GameSystem::set_video_mode(unsigned int width, unsigned int height, bool fullscreen) {
    _window_width = width;
    _window_height = height;
    _fullscreen = fullscreen;
    if (!_window) return;

    if (_fullscreen) {
        sf::VideoMode mode = sf::VideoMode::getDesktopMode();
        _window->create(mode, _title, sf::Style::Fullscreen);
        _apply_view(mode.width, mode.height);
    } else {
        _window->create(sf::VideoMode(_window_width, _window_height), _title, sf::Style::Default);
        _apply_view(_window_width, _window_height);
    }
    _window->setFramerateLimit(60);
}

void GameSystem::toggle_fullscreen() {
    set_video_mode(_window_width, _window_height, !_fullscreen);
}

void GameSystem::cycle_resolution() {
    _res_index = (_res_index + 1) % 3;
    set_video_mode(kResolutions[_res_index].x, kResolutions[_res_index].y, false);
}

bool GameSystem::is_fullscreen() { return _fullscreen; }

sf::Vector2u GameSystem::get_resolution() {
    if (_window) return _window->getSize();
    return {_window_width, _window_height};
}

void GameSystem::start(unsigned int width, unsigned int height, 
                      const std::string& name, const float &time_step){
    _title = name;
    _logical_width = width;
    _logical_height = height;
    _window_width = width;
    _window_height = height;
    _fullscreen = false;

    sf::RenderWindow window(sf::VideoMode({width, height}), name, sf::Style::Default);
    _window = &window;
    window.setFramerateLimit(60);
    _apply_view(width, height);

    _init();
    Renderer::initialise(window);
    sf::Event event;
    sf::Clock clock;

    while(window.isOpen()){
      float dt = std::min(clock.restart().asSeconds(), 0.05f);
      while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
          window.close();
          _window = nullptr;
          clean();
          return;
        }
        if (event.type == sf::Event::Resized) {
          _apply_view(event.size.width, event.size.height);
        }
        if (event.type == sf::Event::KeyPressed) {
          if (event.key.code == sf::Keyboard::Escape) {
            window.close();
          } else if (event.key.code == sf::Keyboard::F11) {
            toggle_fullscreen();
          } else if (event.key.code == sf::Keyboard::F10) {
            cycle_resolution();
          }
        }
      }
      window.clear();
      _update(dt);
      _render();
      window.display();
    }
    _window = nullptr;
    window.close();
    clean();
}

void GameSystem::set_active_scene(const std::shared_ptr<Scene> &act_sc){
  _active_scene = act_sc;
}

void GameSystem::_init() {

}

void GameSystem::clean(){
  _active_scene->unload();
}

void GameSystem::_update(const float &dt){
  _active_scene->update(dt);
  Renderer::update(dt);
}

void GameSystem::_render(){
  _active_scene->render();
  Renderer::render();
}

void Scene::update(const float &dt){
  for(std::shared_ptr<Entity> &ent: _entities.list){
    ent->update(dt);
  }
}

void Scene::render(){
    for(std::shared_ptr<Entity> &ent: _entities.list){
      ent->render();
    }
}

void Scene::unload(){
  _entities.list.clear();
}