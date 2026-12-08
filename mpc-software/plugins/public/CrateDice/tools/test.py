#!/usr/bin/env python3
import subprocess
from pathlib import Path
p=Path(__file__).resolve().parents[1]
out=p/'build';out.mkdir(exist_ok=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/core_test.cpp'),'-o',str(out/'core_test')],check=True)
subprocess.run([str(out/'core_test')],check=True)

sdk=p.parents[2]/'third_party/mpc-plugin-builder-sdk'
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-fsanitize=undefined','-I'+str(sdk/'framework'),str(p/'tests/sampler_test.cpp'),'-o',str(out/'sampler_test')],check=True)
subprocess.run([str(out/'sampler_test')],check=True)

subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-fsanitize=undefined','-I'+str(sdk/'framework'),str(p/'tests/workspace_test.cpp'),'-o',str(out/'workspace_test')],check=True)
subprocess.run([str(out/'workspace_test')],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-g","-Wall","-Wextra","-Werror","-fsanitize=undefined",str(p/"tests/repeat_test.cpp"),"-o",str(out/"repeat_test")],check=True)
subprocess.run([str(out/"repeat_test")],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-g","-Wall","-Wextra","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/repeat_sampler_test.cpp"),"-o",str(out/"repeat_sampler_test")],check=True)
subprocess.run([str(out/"repeat_sampler_test")],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/pattern_test.cpp'),'-o',str(out/'pattern_test')],check=True)
subprocess.run([str(out/'pattern_test')],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/midi_test.cpp'),'-o',str(out/'midi_test')],check=True)
subprocess.run([str(out/'midi_test')],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/pattern16_test.cpp'),'-o',str(out/'pattern16_test')],check=True)
subprocess.run([str(out/'pattern16_test')],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/editor_test.cpp'),'-o',str(out/'editor_test')],check=True)
subprocess.run([str(out/'editor_test')],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/random_pattern_test.cpp'),'-o',str(out/'random_pattern_test')],check=True)
subprocess.run([str(out/'random_pattern_test')],check=True)
subprocess.run(['clang++','-std=c++17','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'tests/density_test.cpp'),'-o',str(out/'density_test')],check=True)
subprocess.run([str(out/'density_test')],check=True)

subprocess.run(["clang++","-std=c++17","-O2","-g","-Wall","-Wextra","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/render_stress_test.cpp"),"-o",str(out/"render_stress_test")],check=True)
subprocess.run([str(out/"render_stress_test")],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-g","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/idle_selection_test.cpp"),"-o",str(out/"idle_selection_test")],check=True)
subprocess.run([str(out/"idle_selection_test")],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-g","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/startup_silence_test.cpp"),"-o",str(out/"startup_silence_test")],check=True)
subprocess.run([str(out/"startup_silence_test")],check=True)

for test in ("end_fill_test","break_test","three_bar_test","pending_pattern_test","loop_library_test","fx_test","distortion_modes_test","xpm_fx_test","wav_export_test","step_alignment_test","cursor_test","navigation_test"):
    subprocess.run(["clang++","-std=c++17","-O2","-Wall","-Wextra","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests"/(test+".cpp")),"-o",str(out/test)],check=True)
    subprocess.run([str(out/test)],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-Wall","-Wextra","-Werror","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/project_test.cpp"),"-o",str(out/"project_test")],check=True)
subprocess.run(["python3",str(p/"tests/project_files_test.py")],check=True)

subprocess.run(["clang++","-std=c++17","-O1","-g","-Wall","-Wextra","-Werror","-fsanitize=undefined","-I"+str(sdk/"framework"),str(p/"tests/long_sample_test.cpp"),"-o",str(out/"long_sample_test")],check=True)
subprocess.run([str(out/"long_sample_test"),str(p/"Content/Project/blank.json")],check=True)
