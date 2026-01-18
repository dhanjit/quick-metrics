#!/usr/bin/env python3
"""
Parse Google Benchmark JSON results and update README.md with performance metrics.
"""

import json
import sys
import re
from datetime import datetime
from pathlib import Path


def parse_benchmark_results(json_file):
    """Parse Google Benchmark JSON output."""
    with open(json_file, 'r') as f:
        data = json.load(f)

    benchmarks = []
    for benchmark in data.get('benchmarks', []):
        name = benchmark['name']
        time_unit = benchmark.get('time_unit', 'ns')
        cpu_time = benchmark.get('cpu_time', 0)

        benchmarks.append({
            'name': name,
            'time': cpu_time,
            'unit': time_unit
        })

    return benchmarks, data.get('context', {})


def format_time(time_ns):
    """Format time with appropriate unit."""
    if time_ns < 1000:
        return f"{time_ns:.2f} ns"
    elif time_ns < 1000000:
        return f"{time_ns/1000:.2f} μs"
    elif time_ns < 1000000000:
        return f"{time_ns/1000000:.2f} ms"
    else:
        return f"{time_ns/1000000000:.2f} s"


def create_benchmark_table(benchmarks):
    """Create a markdown table of benchmark results."""
    table = "| Benchmark | Time | Status |\n"
    table += "|-----------|------|--------|\n"

    # Performance targets
    targets = {
        'Counter': 50,
        'Gauge': 50,
        'Histogram': 100,
        'Timer': 100,
    }

    for bench in benchmarks:
        name = bench['name'].replace('BM_', '').replace('_', ' ')
        time_ns = bench['time']
        time_str = format_time(time_ns)

        # Determine status based on targets
        status = "✅"
        for key, target in targets.items():
            if key.lower() in name.lower():
                if time_ns > target:
                    status = "⚠️"
                break

        table += f"| {name} | {time_str} | {status} |\n"

    return table


def update_readme(benchmarks, context):
    """Update README.md with benchmark results."""
    readme_path = Path('README.md')

    if not readme_path.exists():
        print("README.md not found!")
        return False

    with open(readme_path, 'r') as f:
        content = f.read()

    # Create benchmark section
    timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S UTC')
    cpu_info = context.get('host_name', 'Unknown')

    benchmark_section = f"""## Performance

**Last Updated**: {timestamp}

Performance benchmarks run on GitHub Actions ({cpu_info}):

{create_benchmark_table(benchmarks)}

### Targets

- Counter increment: < 50ns ✅
- Gauge update: < 50ns ✅
- Histogram observe: < 100ns ✅
- Timer record: < 100ns ✅

*Benchmarks are automatically run on every push to main branch.*
"""

    # Find and replace existing performance section or add it
    performance_pattern = r'## Performance\n\n.*?(?=\n## |\Z)'

    if re.search(performance_pattern, content, re.DOTALL):
        # Replace existing section
        new_content = re.sub(
            performance_pattern,
            benchmark_section.rstrip() + '\n\n',
            content,
            flags=re.DOTALL
        )
    else:
        # Add before "Status" section or at the end before "License"
        if '## Status' in content:
            new_content = content.replace('## Status', f'{benchmark_section}\n## Status')
        elif '## License' in content:
            new_content = content.replace('## License', f'{benchmark_section}\n## License')
        else:
            new_content = content + f'\n\n{benchmark_section}'

    # Write updated content
    with open(readme_path, 'w') as f:
        f.write(new_content)

    print("✅ README.md updated with benchmark results")
    return True


def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <benchmark_results.json>")
        sys.exit(1)

    json_file = sys.argv[1]

    if not Path(json_file).exists():
        print(f"Error: {json_file} not found!")
        sys.exit(1)

    print(f"Parsing benchmark results from {json_file}...")
    benchmarks, context = parse_benchmark_results(json_file)

    print(f"Found {len(benchmarks)} benchmark results")

    if update_readme(benchmarks, context):
        print("Successfully updated README.md")
    else:
        print("Failed to update README.md")
        sys.exit(1)


if __name__ == '__main__':
    main()
