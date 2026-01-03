 add_rules("mode.debug", "mode.release")
set_languages("c++23")  -- Kluczowe dla std::chrono i parsowania dat

add_includedirs("include")

-- Obsługa błędów i ostrzeżeń
set_warnings("all", "extra")

target("todo_app")
    set_kind("binary")
    add_files("src/*.cpp") -- Zakładając, że pliki są w głównym folderze

target("unit_tests")
    set_kind("binary")
    add_files("include/task.cpp", "tests/test_task.cpp")

    add_tests("logic_chceck")