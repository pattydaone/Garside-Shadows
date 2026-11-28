{
    inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.11";

    outputs = { nixpkgs, self, ... }:
    let
        version = "1.0.0";

        forSupportedSystems = f: nixpkgs.lib.genAttrs
            [ "x86_64-linux" "aarch64-linux" "aarch64-darwin" ]
            (system:
                let
                    pkgs = nixpkgs.legacyPackages.${system};
                    pythonEnv = pkgs.python314.withPackages (ps: [ ps.plotly ps.numpy ]);
                in
                f { inherit system pkgs pythonEnv; });
    in {
        devShells = forSupportedSystems ({ pkgs, pythonEnv, ... }: {
            default = pkgs.mkShell {
                buildInputs = [ pythonEnv ];
            };
        });

        checks = forSupportedSystems ({ system, ... }: {
            default = self.packages.${system}.default;
        });

        packages = forSupportedSystems ({ pkgs, pythonEnv, ... }: {
            default = pkgs.stdenv.mkDerivation {
                inherit version;
                pname = "garside-shadows";
                src = ./.;

                nativeBuildInputs = [ pythonEnv ];

                buildPhase = ''
                    runHook preBuild
                    make -C src
                    runHook postBuild
                '';

                doCheck = true;
                checkPhase = ''
                    runHook preCheck
                    make -C src test
                    ./bin/tests
                    runHook postCheck
                '';

                installPhase = ''
                    runHook preInstall

                    mkdir -p $out/bin $out/share/scripts
                    cp bin/main $out/bin/main
                    cp -r scripts/. $out/share/scripts/

                    cat > $out/bin/garside-shadows <<EOF
                    #!${pkgs.stdenv.shell}
                    $out/bin/main
                    exec ${pythonEnv}/bin/python3 $out/share/scripts/A2.py
                    EOF
                    chmod +x $out/bin/garside-shadows

                    runHook postInstall
                '';

                meta.mainProgram = "garside-shadows";
            };
        });
    };
}
