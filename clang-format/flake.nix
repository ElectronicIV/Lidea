{
  description = "clang-format";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    packages.${system}.default = pkgs.stdenv.mkDerivation {
      pname = "clang-format";
      version = "latest";

      src = pkgs.fetchFromGitHub {
        owner = "llvm";
        repo = "llvm-project";
        rev = "c30c2f4f3e4c6793c48ae53e0d22b0ab191f9602";
        sha256 = "Sg6I4uHM6hjsJkbGewByVtSLKnJSnC9cTpvS/iYuLO0=";
        fetchSubmodules = false;
      };

      nativeBuildInputs = with pkgs; [
        cmake
        ninja
      ];

      buildInputs = with pkgs; [
        python3
      ];

      sourceRoot = "source/llvm";

      cmakeFlags = [
        "-G"
        "Ninja"
        "-DLLVM_ENABLE_PROJECTS=clang"
        "-DCMAKE_BUILD_TYPE=Release"
        "-DLLVM_BUILD_TOOLS=OFF"
        "-DLLVM_INCLUDE_TESTS=OFF"
        "-DCLANG_ENABLE_ARCMT=OFF"
        "-DCLANG_ENABLE_STATIC_ANALYZER=OFF"
        "-DLLVM_TARGETS_TO_BUILD=X86"
      ];

      ninjaFlags = ["clang-format"];

      installPhase = ''
        mkdir -p $out/bin
        cp bin/clang-format $out/bin/
      '';
    };
  };
}
