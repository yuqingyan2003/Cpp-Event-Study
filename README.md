# C++ Earnings Event Study and Bootstrap Analysis

A C++11 event-study application for measuring how Russell 3000 stocks react around earnings announcements. The program retrieves adjusted prices, calculates market-adjusted abnormal returns against the IWV benchmark, groups firms by earnings surprise, and compares average and cumulative abnormal-return paths through bootstrap resampling.

## Research Workflow

```text
Earnings announcements + sector data + daily prices
        -> event-window returns relative to IWV
        -> sector-neutral Beat / Meet / Miss portfolios
        -> bootstrap AAR and CAAR distributions
        -> console reports and comparative CAAR chart
```

## Quantitative Methods

- Builds a configurable `2N+1`-price event window around each announcement (`N = 30–60`).
- Calculates log returns and market-adjusted abnormal returns relative to the Russell 3000 ETF (IWV).
- Sorts securities within each sector by earnings-surprise percentage, removes the top and bottom 2%, and divides the remainder into Beat, Meet, and Miss groups.
- Repeatedly samples each group and estimates average AAR, average CAAR, and their cross-bootstrap standard deviations.
- Plots the three group-level CAAR curves with the earnings announcement marked as event day zero.

## Architecture

| Component | Responsibility |
|---|---|
| `DataLoader` / `CurlLoader` | Parse earnings and sector files, resolve event windows, and retrieve adjusted prices |
| `Stock` / `Market` | Store security data and calculate stock, benchmark, and abnormal returns |
| `GroupManager` | Construct sector-neutral earnings-surprise portfolios and draw bootstrap samples |
| `BootstrapEngine` | Aggregate AAR/CAAR paths and estimate bootstrap means and standard deviations |
| `Matrix` | Provide vector arithmetic, cumulative sums, means, and standard deviations |
| `Menu_support` / `gnuplot` | Drive the interactive workflow and visualize group CAAR paths |

## Build

Requirements:

- A C++11-compatible compiler
- `libcurl`
- `gnuplot` for charts (optional for calculation and tests)

```bash
make
./Main
```

## Data Configuration

The main application expects the following files in the repository root:

- `Russell3000EarningsAnnouncements.csv` — included earnings-announcement sample
- `iShares-Russell-3000-ETF_fund.csv` — ticker-to-sector mapping
- `Businessdate.txt` and `Date.txt` — trading and calendar date sequences
- `api_token.txt` — an [EOD Historical Data](https://eodhd.com/) API token used to retrieve stock and IWV prices

`api_token.txt` is excluded from version control. Never commit an API credential.

## Tests

The numerical, grouping, and bootstrap tests use synthetic data and do not require an API token:

```bash
make test
```

The network-backed loader workflow can be exercised separately with `testDataLoaderMain.cpp` after the required data and API token are configured.

## Technology

C++11, STL containers and algorithms, object-oriented design, libcurl, Make, gnuplot, bootstrap resampling, and event-study methodology.

## Attribution

This repository contains a team coursework project. File-level edit-history comments preserve the original contributor attribution; this README describes the integrated system without assigning all components to a single author.
