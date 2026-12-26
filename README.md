# Winux

## What is Winux?

Winux is a dynamic theming tool for Windows, inspired by the customization and theming tools commonly found on Linux.

Instead of manually changing the colors of every application whenever I change my wallpaper, Winux takes the colors from the wallpaper and applies them to different applications automatically.

But I don't want Winux to be limited to just a few applications that I personally use. I want users to eventually be able to add their own applications, define their configuration files and decide which colors should go where.

**Winux** is written primarily in **C** and **C++**.

## Roadmap

### Planned features

- Automatically detect wallpaper changes and apply a new theme.
- Start Winux automatically when Windows starts.
- Improve CLI handling and add more command-line options.
- Add support for more applications.
- Support more configuration formats (JSON, INI, YAML, CSS,etc...).
- Allow users to add their own applications and color mappings.
- Improve error handling and configuration management.

### Known issues

- YAML mutator not working as intented. [FIXED]
- Verify file paths and working directory handling after the project restructure.
- Improve error handling and debugging output.

### Future ideas

- Let users create and share their own application configurations.
- developing own scripting language
- Make the application configuration system more flexible.
- might ditch the current mutator approach and use matugens config file instead

## Contributing

Contributions are welcome! If you'd like to help improve Winux, feel free to contribute.

You can contribute by:

- Reporting bugs or issues.
- Suggesting new features or improvements.
- Adding support for new applications.
- Improving existing configuration writers.
- Improving documentation.

### How to contribute

1. Fork this repository.
2. Clone your fork.
3. Create a new branch for your changes.
4. Make your changes and test them.
5. Commit and push your changes.
6. Open a Pull Request.

**Note:** AI tools are allowed to a certain extent, but please don't rely on them to do all the work. Contributions should reflect your own effort and understanding of the code.

## Version

Winux — In development

Made by k3iz3r.
