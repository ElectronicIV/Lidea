#include "Window.hpp"
#include <iostream>

Window::Window()
: m_button("Hello World")   // creates a new button with label "Hello World".
{
  // Sets the margin around the button.
  m_button.set_margin_start(10);
  m_button.set_margin_end(10);
  m_button.set_margin_top(10);
  m_button.set_margin_bottom(10);

  m_button.signal_clicked().connect(sigc::mem_fun(*this, &Window::on_button_clicked));

  // This packs the button into the Window (a container).
  add(m_button);
}

Window::~Window()
{
}

void Window::on_button_clicked()
{
  std::cout << "Hello World" << std::endl;
}
