
$files = Get-ChildItem .\src\*.cpp | ForEach-Object { $_.FullName }

$buildArgs = @(
    $files
    "-o", "web/index.html"
    "-std=c++17"
    "-O3"
    "-I", "C:\raylib\raylib\src"
    "C:\raylib\raylib\src\libraylib.web.a"
    "-DPLATFORM_WEB"
    "-s", "USE_GLFW=3"
    "-s", "ALLOW_MEMORY_GROWTH=1"
    "-s", "INITIAL_MEMORY=67108864"
    "-s", "ASSERTIONS=0"
    "-s", "ENVIRONMENT=web"
    "-s", "FILESYSTEM=0"
)

& em++ @buildArgs
