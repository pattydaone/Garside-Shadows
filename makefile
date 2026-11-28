all:
	cd src && make
test:
	cd src && make test
	./bin/tests
venv:
	mkdir .venv
	python -m venv .venv
	.venv/bin/pip install plotly
	.venv/bin/pip install numpy
run:
	./bin/main
	.venv/bin/python3 scripts/A2.py
