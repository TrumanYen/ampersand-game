#pragma once

#include <toolkit/tui/adapter/tuiColor.h>
#include <string>
#include <toolkit/core/domain/vector2d.h>

class TuiString {
public:
  TuiString(const std::string &string, TuiColor color,
            const Vector2D<int> &location);
  ~TuiString();

  const char *const string() const;
  std::string_view stringView() const;
  TuiColor color() const;
  const Vector2D<int> &location() const;

  TuiString withString(const std::string &string) const;
  TuiString withColor(TuiColor color) const;
  TuiString withLocation(const Vector2D<int> &location) const;

private:
  std::string string_;
  TuiColor color_;
  Vector2D<int> location_;
};
