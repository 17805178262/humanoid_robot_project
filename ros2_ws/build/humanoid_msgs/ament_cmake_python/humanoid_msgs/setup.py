from setuptools import find_packages
from setuptools import setup

setup(
    name='humanoid_msgs',
    version='0.1.0',
    packages=find_packages(
        include=('humanoid_msgs', 'humanoid_msgs.*')),
)
